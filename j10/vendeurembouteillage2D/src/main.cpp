#include <iostream>
#include"NKLogger/NkLog.h"
#include "../../regles/Player.h"
#include "../../regles/Client.h"

int main()
{
    Player player1(1, 100.0f, 200.0f);
    Player player2(2, 300.0f, 200.0f);

    player1.move(10.0f, 5.0f);
    player2.move(-20.0f, 0.0f);
    Client client1(
             1,
             150.0f,
             200.0f,
             Inventory::Product::Water,
             2
         );

    logger.Info( "Vendeur 1\n");
    std::cout << "X : " << player1.getX() << '\n';
    std::cout << "Y : " << player1.getY() << '\n';

    std::cout << "\nVendeur 2\n";
    std::cout << "X : " << player2.getX() << '\n';
    std::cout << "Y : " << player2.getY() << '\n';

      std::cout << "Identifiant : " << client1.getId() << '\n';

      std::cout << "Position X : " << client1.getX() << '\n';

      std::cout << "Position Y : " << client1.getY() << '\n';

      std::cout << "Quantite demandee : "
                << client1.getRequestedQuantity() << '\n';

      std::cout << "Client present : "
                << client1.isPresent() << '\n';

      client1.leave();

      std::cout << "Client present apres depart : "
                << client1.isPresent() << '\n';

    return 0;
}