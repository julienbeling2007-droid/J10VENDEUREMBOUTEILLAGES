#include "../regles/inventory.h"
#include "NKLogger/NkLog.h"
#include "../regles/Sauvegarde.h"
#include <iostream>

// Une partie enregistrée doit être relue à l'identique
static bool testSauvegarde()
{
    Inventory stock;
    CashRegister caisse;
    stock.sell(Inventory::Product::Water, 3);
    stock.restock(Inventory::Product::Tissues, 5);
    caisse.deposit(750);

    nkentseu::nk_uint8 octets[SAUVEGARDE_TAILLE];
    ecrirePartie(stock, caisse, octets);

    Inventory stockRelu;
    CashRegister caisseRelue;
    if (!lirePartie(octets, SAUVEGARDE_TAILLE, stockRelu, caisseRelue))
        return false;

    if (stockRelu.getStock(Inventory::Product::Water) != 17 ||
        stockRelu.getStock(Inventory::Product::Peanuts) != 20 ||
        stockRelu.getStock(Inventory::Product::Tissues) != 25 ||
        caisseRelue.getBalance() != 750)
        return false;

    // Un fichier coupé ou d'une autre version doit être refusé
    if (lirePartie(octets, SAUVEGARDE_TAILLE - 1, stockRelu, caisseRelue))
        return false;

    octets[4] = 2;
    return !lirePartie(octets, SAUVEGARDE_TAILLE, stockRelu, caisseRelue);
}

int main()
{
    Inventory inventory;

    // Afficher le stock initial
    logger.Info("{0}", inventory.getStock(
        Inventory::Product::Water
    ) << '\n');

    // Vendre 3 bouteilles d'eau
    inventory.sell(Inventory::Product::Water, 3);

    // Afficher le nouveau stock
    logger.Info("{0}", inventory.getStock(
        Inventory::Product::Water
    ) << '\n');

    // Ajouter 10 bouteilles
    inventory.restock(Inventory::Product::Water, 10);

    logger.Info ("{0}", inventory.getStock(
        Inventory::Product::Water
    ) << '\n');

    const bool ok = testSauvegarde();
    std::cout << (ok ? "Sauvegarde : OK" : "Sauvegarde : ECHEC") << '\n';

    return ok ? 0 : 1;
}