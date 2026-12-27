
#ifndef GAME_H
#define GAME_H

#include "NKCore/NkTypes.h"

#include "Inventory.h"
#include "CashRegister.h"
#include "Player.h"
#include "Client.h"

class Game
{
public:

    // Constructeur
    Game() noexcept;

    // Initialiser une partie
    void initialize() noexcept;

    // Consulter les composants du jeu
    Inventory& getInventory() noexcept;

    CashRegister& getCashRegister() noexcept;

    Player& getPlayer(nkentseu::nk_uint8 index) noexcept;

    // Effectuer une vente
    nkentseu::nk_bool sell(
        Client& client
    ) noexcept;

private:

    Inventory m_inventory;

    CashRegister m_cashRegister;

    Player m_players[2];
};

#endif
