
#include "NkLogger/NkLog.h"
#include <iostream>
#include"NKLogger/NkLog.h"
#include "../../regles/Player.h"
#include "../../regles/Client.h"
#include "../../regles/Game.h"

int main()
{
    Game game;

    game.initialize();

    logger.Info( "Vendeur 1\n");
    std::cout << "X : " << player1.getX() << '\n';
    std::cout << "Y : " << player1.getY() << '\n';
    Client client(
        1,
        150.0f,
        200.0f,
        Inventory::Product::Water,
        2
    );

    std::cout << "Stock initial : "
              << game.getInventory().getStock(
                  Inventory::Product::Water
              ) << '\n';

    bool success = game.sell(client);

    std::cout << "Vente reussie : " << success << '\n';

    std::cout << "Stock restant : "
              << game.getInventory().getStock(
                  Inventory::Product::Water
              ) << '\n';

    std::cout << "Argent dans la caisse : "
              << game.getCashRegister().getBalance()
              << " FCFA\n";

    std::cout << "Client present : "
              << client.isPresent() << '\n';

    return 0;
}
