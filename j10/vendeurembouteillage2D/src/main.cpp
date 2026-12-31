#include "NkLogger/NkLog.h"
#include "../../regles/Game.h"

#include <iostream>

int main()
{
    Game game;

    // Initialiser la partie
    game.initialize();

    // Créer un client
    Client client(
        1,
        150.0f,
        200.0f,
        Inventory::Product::Water,
        2
    );

    // Ajouter le client à la partie
    if (!game.addClient(client))
    {
        return 1;
    }

    // Afficher le stock initial
    std::cout << "Stock initial : "
              << game.getInventory().getStock(
                     Inventory::Product::Water
                 ) << '\n';

    // Effectuer la vente sur le client enregistré
    bool success = game.sell(game.getClient(0));

    std::cout << "Vente reussie : " << success << '\n';

    // Afficher le stock restant
    std::cout << "Stock restant : "
              << game.getInventory().getStock(
                     Inventory::Product::Water
                 ) << '\n';

    // Afficher l'argent
    std::cout << "Argent dans la caisse : "
              << game.getCashRegister().getBalance()
              << " FCFA\n";

    // Afficher le nombre de clients présents
    std::cout << "Clients presents : "
              << static_cast<unsigned int>(game.getClientCount())
              << '\n';

    return 0;
}