
#include "../regles/inventory.h"
#include "../regles/CashRegister.h"
#include "../regles/Player.h"
#include "../regles/Client.h"
#include "../regles/Sauvegarde.h"

#include <iostream>

// Vérifier que toute la partie est sauvegardée et restaurée.
static bool testSauvegarde()
{
    // ------------------------------------
    // 1. Préparer la partie initiale
    // ------------------------------------

    Inventory stock;
    CashRegister caisse;

    stock.sell(Inventory::Product::Water, 3);
    stock.restock(Inventory::Product::Tissues, 5);

    caisse.deposit(750);

    Player joueurs[2] =
    {
        Player(1, 100.0f, 200.0f),
        Player(2, 300.0f, 400.0f)
    };

    joueurs[0].setActive(true);
    joueurs[1].setActive(false);

    Client clients[10];

    clients[0] = Client(
        1,
        150.0f,
        250.0f,
        Inventory::Product::Water,
        2
    );

    clients[1] = Client(
        2,
        350.0f,
        450.0f,
        Inventory::Product::Peanuts,
        3
    );

    // ------------------------------------
    // 2. Effectuer la sauvegarde
    // ------------------------------------

    nkentseu::nk_uint8 octets[SAUVEGARDE_TAILLE];

    if (!ecrirePartie(stock, caisse, joueurs, clients, octets))
        return false;

    // ------------------------------------
    // 3. Préparer une partie de réception
    // ------------------------------------

    Inventory stockRelu;
    CashRegister caisseRelue;

    // Les identifiants des joueurs doivent correspondre
    // à ceux enregistrés dans la sauvegarde.
    Player joueursRelus[2] =
    {
        Player(1, 0.0f, 0.0f),
        Player(2, 0.0f, 0.0f)
    };

    Client clientsRelus[10];

    // ------------------------------------
    // 4. Charger la sauvegarde
    // ------------------------------------

    if (!lirePartie(
        octets,
        SAUVEGARDE_TAILLE,
        stockRelu,
        caisseRelue,
        joueursRelus,
        clientsRelus
    ))
    {
        return false;
    }

    // ------------------------------------
    // 5. Vérifier les stocks et la caisse
    // ------------------------------------

    if (stockRelu.getStock(Inventory::Product::Water) != 17)
        return false;

    if (stockRelu.getStock(Inventory::Product::Peanuts) != 20)
        return false;

    if (stockRelu.getStock(Inventory::Product::Tissues) != 25)
        return false;

    if (caisseRelue.getBalance() != 750)
        return false;

    // ------------------------------------
    // 6. Vérifier les vendeurs
    // ------------------------------------

    if (joueursRelus[0].getX() != 100.0f ||
        joueursRelus[0].getY() != 200.0f ||
        !joueursRelus[0].isActive())
    {
        return false;
    }

    if (joueursRelus[1].getX() != 300.0f ||
        joueursRelus[1].getY() != 400.0f ||
        joueursRelus[1].isActive())
    {
        return false;
    }

    // ------------------------------------
    // 7. Vérifier les clients
    // ------------------------------------

    if (!clientsRelus[0].isPresent() ||
        clientsRelus[0].getId() != 1 ||
        clientsRelus[0].getRequestedProduct() !=
            Inventory::Product::Water ||
        clientsRelus[0].getRequestedQuantity() != 2)
    {
        return false;
    }

    if (!clientsRelus[1].isPresent() ||
        clientsRelus[1].getId() != 2 ||
        clientsRelus[1].getRequestedProduct() !=
            Inventory::Product::Peanuts ||
        clientsRelus[1].getRequestedQuantity() != 3)
    {
        return false;
    }

    // Les emplacements restants doivent être libres.
    for (nkentseu::nk_uint32 i = 2; i < 10; ++i)
    {
        if (clientsRelus[i].isPresent())
            return false;
    }

    // ------------------------------------
    // 8. Vérifier le rejet d'une mauvaise taille
    // ------------------------------------

    if (lirePartie(
        octets,
        SAUVEGARDE_TAILLE - 1,
        stockRelu,
        caisseRelue,
        joueursRelus,
        clientsRelus
    ))
    {
        return false;
    }

    // ------------------------------------
    // 9. Vérifier le rejet d'une mauvaise version
    // ------------------------------------

    octets[4] = 2;

    if (lirePartie(
        octets,
        SAUVEGARDE_TAILLE,
        stockRelu,
        caisseRelue,
        joueursRelus,
        clientsRelus
    ))
    {
        return false;
    }

    return true;
}

// ------------------------------------
// Programme de test
// ------------------------------------

int main()
{
    Inventory inventory;

    std::cout << "Stock initial : "
              << inventory.getStock(
                     Inventory::Product::Water
                 )
              << '\n';

    inventory.sell(Inventory::Product::Water, 3);

    std::cout << "Stock apres vente : "
              << inventory.getStock(
                     Inventory::Product::Water
                 )
              << '\n';

    inventory.restock(Inventory::Product::Water, 10);

    std::cout << "Stock apres reapprovisionnement : "
              << inventory.getStock(
                     Inventory::Product::Water
                 )
              << '\n';

    const bool ok = testSauvegarde();

    std::cout << (ok
        ? "Sauvegarde complete : OK"
        : "Sauvegarde complete : ECHEC")
        << '\n';

    return ok ? 0 : 1;
}
