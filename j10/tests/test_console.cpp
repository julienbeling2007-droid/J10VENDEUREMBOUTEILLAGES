#include "../regles/inventory.h"
#include "NKLogger/NkLog.h"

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

    return 0;
}