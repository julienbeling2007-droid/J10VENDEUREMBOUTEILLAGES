#include "Sauvegarde.h"

using nkentseu::nk_uint8;
using nkentseu::nk_uint32;

// Entier écrit octet par octet, le poids faible en premier
static void ecrireEntier(nk_uint8* sortie, nk_uint32 valeur) noexcept
{
    for (nk_uint32 i = 0; i < 4; ++i)
        sortie[i] = static_cast<nk_uint8>(valeur >> (8 * i));
}

static nk_uint32 lireEntier(const nk_uint8* entree) noexcept
{
    nk_uint32 valeur = 0;
    for (nk_uint32 i = 0; i < 4; ++i)
        valeur |= static_cast<nk_uint32>(entree[i]) << (8 * i);
    return valeur;
}

// Amène le stock d'un produit à la quantité voulue
static void reglerStock(
    Inventory& stock, Inventory::Product produit, nk_uint32 voulu) noexcept
{
    const nk_uint32 actuel = stock.getStock(produit);
    if (voulu > actuel)
        stock.restock(produit, voulu - actuel);
    else if (voulu < actuel)
        stock.sell(produit, actuel - voulu);
}

void ecrirePartie(
    const Inventory& stock,
    const CashRegister& caisse,
    nk_uint8 (&octets)[SAUVEGARDE_TAILLE]) noexcept
{
    octets[0] = 'J';
    octets[1] = '1';
    octets[2] = '0';
    octets[3] = 'S';
    octets[4] = SAUVEGARDE_VERSION;

    ecrireEntier(octets + 5, stock.getStock(Inventory::Product::Water));
    ecrireEntier(octets + 9, stock.getStock(Inventory::Product::Peanuts));
    ecrireEntier(octets + 13, stock.getStock(Inventory::Product::Tissues));
    ecrireEntier(octets + 17, caisse.getBalance());
}

nkentseu::nk_bool lirePartie(
    const nk_uint8* octets,
    nk_uint32 taille,
    Inventory& stock,
    CashRegister& caisse) noexcept
{
    if (octets == nullptr || taille != SAUVEGARDE_TAILLE)
        return false;

    if (octets[0] != 'J' || octets[1] != '1' ||
        octets[2] != '0' || octets[3] != 'S' ||
        octets[4] != SAUVEGARDE_VERSION)
        return false;

    reglerStock(stock, Inventory::Product::Water, lireEntier(octets + 5));
    reglerStock(stock, Inventory::Product::Peanuts, lireEntier(octets + 9));
    reglerStock(stock, Inventory::Product::Tissues, lireEntier(octets + 13));

    caisse = CashRegister();
    caisse.deposit(lireEntier(octets + 17));
    return true;
}
