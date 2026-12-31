
#include "Game.h"
#include "FichierSauvegarde.h"

// Constructeur
Game::Game() noexcept
    : m_inventory(),
      m_cashRegister(),
      m_players{
          Player(1, 100.0f, 200.0f),
          Player(2, 300.0f, 200.0f)
      },
      m_clients{}
{
}

// Initialiser une nouvelle partie
void Game::initialize() noexcept
{
    // Réinitialiser l'inventaire et la caisse
    m_inventory = Inventory();
    m_cashRegister = CashRegister();

    // Réinitialiser les joueurs
    m_players[0].setPosition(100.0f, 200.0f);
    m_players[1].setPosition(300.0f, 200.0f);

    m_players[0].setActive(true);
    m_players[1].setActive(true);

    // Supprimer tous les clients de la partie
    for (nkentseu::nk_uint8 i = 0; i < MAX_CLIENTS; ++i)
    {
        m_clients[i] = Client();
    }
}

// Accéder à l'inventaire
Inventory& Game::getInventory() noexcept
{
    return m_inventory;
}

// Accéder à la caisse
CashRegister& Game::getCashRegister() noexcept
{
    return m_cashRegister;
}

// Accéder à un joueur
Player& Game::getPlayer(nkentseu::nk_uint8 index) noexcept
{
    if (index == 0)
    {
        return m_players[0];
    }

    return m_players[1];
}

// Accéder à un client
Client& Game::getClient(nkentseu::nk_uint8 index) noexcept
{
    if (index >= MAX_CLIENTS)
    {
        return m_clients[0];
    }

    return m_clients[index];
}

// Ajouter un client dans l'embouteillage
nkentseu::nk_bool Game::addClient(const Client& client) noexcept
{
    if (!client.isPresent())
    {
        return false;
    }

    for (nkentseu::nk_uint8 i = 0; i < MAX_CLIENTS; ++i)
    {
        if (!m_clients[i].isPresent())
        {
            m_clients[i] = client;
            return true;
        }
    }

    // Aucun emplacement disponible
    return false;
}

// Compter les clients encore présents dans l'embouteillage
nkentseu::nk_uint8 Game::getClientCount() const noexcept
{
    nkentseu::nk_uint8 count = 0;

    for (nkentseu::nk_uint8 i = 0; i < MAX_CLIENTS; ++i)
    {
        if (m_clients[i].isPresent())
        {
            ++count;
        }
    }

    return count;
}

// Effectuer une vente à un client
nkentseu::nk_bool Game::sell(Client& client) noexcept
{
    // Vérifier si le client est toujours présent
    if (!client.isPresent())
    {
        return false;
    }

    Inventory::Product product = client.getRequestedProduct();
    nkentseu::nk_uint32 quantity = client.getRequestedQuantity();

    // Vérifier et retirer le stock
    if (!m_inventory.sell(product, quantity))
    {
        return false;
    }

    // Prix unitaire d'un produit
    constexpr nkentseu::nk_uint32 PRICE = 500;

    // Éviter un dépassement lors du calcul du prix total
    if (quantity > static_cast<nkentseu::nk_uint32>(-1) / PRICE)
    {
        m_inventory.restock(product, quantity);
        return false;
    }

    nkentseu::nk_uint32 total = quantity * PRICE;

    // Ajouter l'argent dans la caisse
    if (!m_cashRegister.deposit(total))
    {
        // Annuler la vente si le dépôt échoue
        m_inventory.restock(product, quantity);
        return false;
    }

    // Le client quitte l'embouteillage
    client.leave();

    return true;
}

// Sauvegarder la partie
nkentseu::nk_bool Game::saveGame(const char* chemin) const noexcept
{
    if (chemin == nullptr)
    {
        return false;
    }

    return sauverFichier(
        chemin,
        m_inventory,
        m_cashRegister,
        m_players,
        m_clients
    );
}

// Charger une partie sauvegardée
nkentseu::nk_bool Game::loadGame(const char* chemin) noexcept
{
    if (chemin == nullptr)
    {
        return false;
    }

    return chargerFichier(
        chemin,
        m_inventory,
        m_cashRegister,
        m_players,
        m_clients
    );
}
