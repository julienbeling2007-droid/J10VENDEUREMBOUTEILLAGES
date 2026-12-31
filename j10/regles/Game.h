#ifndef GAME_H
#define GAME_H

#include "NKCore/NkTypes.h"

#include "inventory.h"
#include "CashRegister.h"
#include "Player.h"
#include "Client.h"

class Game
{
public:
    static constexpr nkentseu::nk_uint8 MAX_CLIENTS = 10;

    Game() noexcept;

    void initialize() noexcept;

    Inventory& getInventory() noexcept;
    CashRegister& getCashRegister() noexcept;

    Player& getPlayer(nkentseu::nk_uint8 index) noexcept;
    Client& getClient(nkentseu::nk_uint8 index) noexcept;

    nkentseu::nk_bool addClient(const Client& client) noexcept;

    nkentseu::nk_uint8 getClientCount() const noexcept;

    nkentseu::nk_bool sell(Client& client) noexcept;

    nkentseu::nk_bool saveGame(const char* chemin) const noexcept;
    nkentseu::nk_bool loadGame(const char* chemin) noexcept;

private:
    Inventory m_inventory;
    CashRegister m_cashRegister;

    Player m_players[2];

    Client m_clients[MAX_CLIENTS];
};

#endif