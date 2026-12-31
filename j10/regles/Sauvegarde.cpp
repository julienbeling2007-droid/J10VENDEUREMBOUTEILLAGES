#include "Sauvegarde.h"

using nkentseu::nk_uint8;
using nkentseu::nk_uint32;
using nkentseu::nk_float32;

static constexpr nk_uint32 MAX_CLIENTS = 10;
static constexpr nk_uint32 TAILLE_CLIENT = 19;
static constexpr nk_uint32 DEBUT_CLIENTS = 46;

static constexpr nk_float32 LIMITE_COORDONNEE = 42940000.0f;

static void ecrireEntier(
    nk_uint8* sortie,
    nk_uint32 valeur
) noexcept
{
    for (nk_uint32 i = 0; i < 4; ++i)
    {
        sortie[i] = static_cast<nk_uint8>(
            valeur >> (8 * i)
        );
    }
}

static nk_uint32 lireEntier(
    const nk_uint8* entree
) noexcept
{
    nk_uint32 valeur = 0;

    for (nk_uint32 i = 0; i < 4; ++i)
    {
        valeur |= static_cast<nk_uint32>(entree[i]) << (8 * i);
    }

    return valeur;
}

static nkentseu::nk_bool ecrireCoordonnee(
    nk_float32 valeur,
    nk_uint8* sortie
) noexcept
{
    if (valeur != valeur ||
        valeur > LIMITE_COORDONNEE ||
        valeur < -LIMITE_COORDONNEE)
    {
        return false;
    }

    sortie[0] = valeur < 0.0f ? 1 : 0;

    nk_float32 absolue = valeur < 0.0f ? -valeur : valeur;

    nk_uint32 centiemes =
        static_cast<nk_uint32>(absolue * 100.0f + 0.5f);

    ecrireEntier(sortie + 1, centiemes);

    return true;
}

static nk_float32 lireCoordonnee(
    const nk_uint8* entree
) noexcept
{
    nk_uint32 centiemes = lireEntier(entree + 1);

    nk_float32 valeur =
        static_cast<nk_float32>(centiemes) / 100.0f;

    return entree[0] == 1 ? -valeur : valeur;
}

static nkentseu::nk_bool coordonneeValide(
    const nk_uint8* entree
) noexcept
{
    return entree[0] <= 1 &&
        lireEntier(entree + 1) <= 4294000000u;
}

static nkentseu::nk_bool reglerStock(
    Inventory& stock,
    Inventory::Product produit,
    nk_uint32 voulu
) noexcept
{
    nk_uint32 actuel = stock.getStock(produit);

    if (voulu > actuel)
        return stock.restock(produit, voulu - actuel);

    if (voulu < actuel)
        return stock.sell(produit, actuel - voulu);

    return true;
}

nkentseu::nk_bool ecrirePartie(
    const Inventory& stock,
    const CashRegister& caisse,
    const Player (&joueurs)[2],
    const Client (&clients)[10],
    nk_uint8 (&octets)[SAUVEGARDE_TAILLE]
) noexcept
{
    // Initialisation de tous les octets.
    for (nk_uint32 i = 0; i < SAUVEGARDE_TAILLE; ++i)
        octets[i] = 0;

    // Signature et version.
    octets[0] = 'J';
    octets[1] = '1';
    octets[2] = '0';
    octets[3] = 'S';
    octets[4] = SAUVEGARDE_VERSION;

    // Stocks.
    ecrireEntier(octets + 5,
        stock.getStock(Inventory::Product::Water));

    ecrireEntier(octets + 9,
        stock.getStock(Inventory::Product::Peanuts));

    ecrireEntier(octets + 13,
        stock.getStock(Inventory::Product::Tissues));

    // Caisse.
    ecrireEntier(octets + 17, caisse.getBalance());

    // Vendeur 1.
    octets[21] = joueurs[0].getId();

    if (!ecrireCoordonnee(joueurs[0].getX(), octets + 22))
        return false;

    if (!ecrireCoordonnee(joueurs[0].getY(), octets + 27))
        return false;

    octets[32] = joueurs[0].isActive() ? 1 : 0;

    // Vendeur 2.
    octets[33] = joueurs[1].getId();

    if (!ecrireCoordonnee(joueurs[1].getX(), octets + 34))
        return false;

    if (!ecrireCoordonnee(joueurs[1].getY(), octets + 39))
        return false;

    octets[44] = joueurs[1].isActive() ? 1 : 0;

    // Nombre de clients présents.
    nk_uint8 nombreClients = 0;

    for (nk_uint32 i = 0; i < MAX_CLIENTS; ++i)
    {
        if (clients[i].isPresent())
            ++nombreClients;
    }

    octets[45] = nombreClients;

    // Enregistrement des clients présents uniquement.
    nk_uint32 position = DEBUT_CLIENTS;

    for (nk_uint32 i = 0; i < MAX_CLIENTS; ++i)
    {
        if (!clients[i].isPresent())
            continue;

        const Client& client = clients[i];

        nk_uint8 produit =
            static_cast<nk_uint8>(client.getRequestedProduct());

        if (produit > 2 || client.getRequestedQuantity() == 0)
            return false;

        ecrireEntier(octets + position, client.getId());

        if (!ecrireCoordonnee(client.getX(), octets + position + 4))
            return false;

        if (!ecrireCoordonnee(client.getY(), octets + position + 9))
            return false;

        octets[position + 14] = produit;

        ecrireEntier(
            octets + position + 15,
            client.getRequestedQuantity()
        );

        position += TAILLE_CLIENT;
    }

    return true;
}

nkentseu::nk_bool lirePartie(
    const nk_uint8* octets,
    nk_uint32 taille,
    Inventory& stock,
    CashRegister& caisse,
    Player (&joueurs)[2],
    Client (&clients)[10]
) noexcept
{
    if (octets == nullptr || taille != SAUVEGARDE_TAILLE)
        return false;

    // Vérification de la signature et de la version.
    if (octets[0] != 'J' ||
        octets[1] != '1' ||
        octets[2] != '0' ||
        octets[3] != 'S' ||
        octets[4] != SAUVEGARDE_VERSION)
    {
        return false;
    }

    // Vérification des vendeurs.
    if (octets[21] != joueurs[0].getId() ||
        octets[33] != joueurs[1].getId())
    {
        return false;
    }

    if (octets[32] > 1 || octets[44] > 1)
        return false;

    if (!coordonneeValide(octets + 22) ||
        !coordonneeValide(octets + 27) ||
        !coordonneeValide(octets + 34) ||
        !coordonneeValide(octets + 39))
    {
        return false;
    }

    nk_uint32 nombreClients = octets[45];

    if (nombreClients > MAX_CLIENTS)
        return false;

    // Préparation des données temporaires.
    Inventory nouveauStock;
    CashRegister nouvelleCaisse;
    Client nouveauxClients[MAX_CLIENTS];

    nk_uint32 eau = lireEntier(octets + 5);
    nk_uint32 arachides = lireEntier(octets + 9);
    nk_uint32 mouchoirs = lireEntier(octets + 13);
    nk_uint32 argent = lireEntier(octets + 17);

    if (!reglerStock(nouveauStock,
        Inventory::Product::Water, eau))
        return false;

    if (!reglerStock(nouveauStock,
        Inventory::Product::Peanuts, arachides))
        return false;

    if (!reglerStock(nouveauStock,
        Inventory::Product::Tissues, mouchoirs))
        return false;

    if (argent != 0 && !nouvelleCaisse.deposit(argent))
        return false;

    // Lecture des clients.
    nk_uint32 position = DEBUT_CLIENTS;

    for (nk_uint32 i = 0; i < nombreClients; ++i)
    {
        nk_uint32 id = lireEntier(octets + position);

        if (id == 0 ||
            !coordonneeValide(octets + position + 4) ||
            !coordonneeValide(octets + position + 9))
        {
            return false;
        }

        nk_uint8 produit = octets[position + 14];

        nk_uint32 quantite =
            lireEntier(octets + position + 15);

        if (produit > 2 || quantite == 0)
            return false;

        nouveauxClients[i] = Client(
            id,
            lireCoordonnee(octets + position + 4),
            lireCoordonnee(octets + position + 9),
            static_cast<Inventory::Product>(produit),
            quantite
        );

        position += TAILLE_CLIENT;
    }

    // Application des données après validation.
    stock = nouveauStock;
    caisse = nouvelleCaisse;

    joueurs[0].setPosition(
        lireCoordonnee(octets + 22),
        lireCoordonnee(octets + 27)
    );

    joueurs[0].setActive(octets[32] == 1);

    joueurs[1].setPosition(
        lireCoordonnee(octets + 34),
        lireCoordonnee(octets + 39)
    );

    joueurs[1].setActive(octets[44] == 1);

    for (nk_uint32 i = 0; i < MAX_CLIENTS; ++i)
        clients[i] = nouveauxClients[i];

    return true;
}