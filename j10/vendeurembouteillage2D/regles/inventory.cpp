
#include "Inventory.h"

// Constructeur
Inventory::Inventory() noexcept
    : m_water(20),
      m_peanuts(20),
      m_tissues(20)
{
}

// Consulter le stock d'un produit
nkentseu::nk_uint32 Inventory::getStock(Product product) const noexcept
{
    switch (product)
    {
        case Product::Water:
            return m_water;

        case Product::Peanuts:
            return m_peanuts;

        case Product::Tissues:
            return m_tissues;

        default:
            return 0;
    }
}

// Vérifier si le stock est suffisant
nkentseu::nk_bool Inventory::hasStock(
    Product product,
    nkentseu::nk_uint32 quantity
) const noexcept
{
    return getStock(product) >= quantity;
}

// Vendre une quantité de marchandises
nkentseu::nk_bool Inventory::sell(
    Product product,
    nkentseu::nk_uint32 quantity
) noexcept
{
    if (quantity == 0 || !hasStock(product, quantity))
    {
        return false;
    }

    switch (product)
    {
        case Product::Water:
            m_water -= quantity;
            return true;

        case Product::Peanuts:
            m_peanuts -= quantity;
            return true;

        case Product::Tissues:
            m_tissues -= quantity;
            return true;

        default:
            return false;
    }
}

// Réapprovisionner le stock
nkentseu::nk_bool Inventory::restock(
    Product product,
    nkentseu::nk_uint32 quantity
) noexcept
{
    if (quantity == 0)
    {
        return false;
    }

    // Valeur maximale possible pour un entier non signé de 32 bits.
    constexpr nkentseu::nk_uint32 MAX_STOCK =
        static_cast<nkentseu::nk_uint32>(-1);

    switch (product)
    {
        case Product::Water:
            if (quantity > MAX_STOCK - m_water)
                return false;

            m_water += quantity;
            return true;

        case Product::Peanuts:
            if (quantity > MAX_STOCK - m_peanuts)
                return false;

            m_peanuts += quantity;
            return true;

        case Product::Tissues:
            if (quantity > MAX_STOCK - m_tissues)
                return false;

            m_tissues += quantity;
            return true;

        default:
            return false;
    }
}
