
#include "Game.h"

Game::Game() noexcept
    : m_inventory(),
      m_cashRegister(),
      m_players{
          Player(1, 100.0f, 200.0f),
          Player(2, 300.0f, 200.0f)
      }
{
}

void Game::initialize() noexcept
{
    // Réinitialisation de la partie
    m_inventory = Inventory();
    m_cashRegister = CashRegister();

    m_players[0].setPosition(100.0f, 200.0f);
    m_players[1].setPosition(300.0f, 200.0f);

    m_players[0].setActive(true);
    m_players[1].setActive(true);
}

Inventory& Game::getInventory() noexcept
{
    return m_inventory;
}

CashRegister& Game::getCashRegister() noexcept
{
    return m_cashRegister;
}

Player& Game::getPlayer(nkentseu::nk_uint8 index) noexcept
{
    if (index == 0)
        return m_players[0];

    return m_players[1];
}

nkentseu::nk_bool Game::sell(Client& client) noexcept
{
    if (!client.isPresent())
        return false;

    Inventory::Product product = client.getRequestedProduct();

    nkentseu::nk_uint32 quantity =
        client.getRequestedQuantity();

    // Vérifier et retirer les marchandises
    if (!m_inventory.sell(product, quantity))
        return false;

    // Prix temporaire : 500 FCFA par unité
    constexpr nkentseu::nk_uint32 PRICE = 500;

    // Vérifier que le montant ne dépasse pas la capacité
    if (quantity > static_cast<nkentseu::nk_uint32>(-1) / PRICE)
    {
        m_inventory.restock(product, quantity);
        return false;
    }

    nkentseu::nk_uint32 total = quantity * PRICE;

    // Ajouter l'argent à la caisse
    if (!m_cashRegister.deposit(total))
    {
        // Annuler la vente si le dépôt échoue
        m_inventory.restock(product, quantity);
        return false;
    }

    // Le client repart après son achat
    client.leave();

    return true;
}
