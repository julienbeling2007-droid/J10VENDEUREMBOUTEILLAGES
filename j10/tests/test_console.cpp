#include "../regles/inventory.h"
#include <iostream>

int main()
{
    Inventory inventory;

    // Afficher le stock initial
    std::cout << inventory.getStock(
        Inventory::Product::Water
    ) << '\n';

    // Vendre 3 bouteilles d'eau
    inventory.sell(Inventory::Product::Water, 3);

    // Afficher le nouveau stock
    std::cout << inventory.getStock(
        Inventory::Product::Water
    ) << '\n';

    // Ajouter 10 bouteilles
    inventory.restock(Inventory::Product::Water, 10);

    std::cout << inventory.getStock(
        Inventory::Product::Water
    ) << '\n';

    return 0;
}