
#ifndef INVENTORY_H
#define INVENTORY_H

#include "NKCore/NkTypes.h"

class Inventory
{
public:

    // Types de marchandises disponibles
    enum class Product : nkentseu::nk_uint8
    {
        Water,
        Peanuts,
        Tissues
    };

    // Constructeur
    Inventory() noexcept;

    // Consulter la quantité disponible
    nkentseu::nk_uint32 getStock(Product product) const noexcept;

    // Vérifier si une quantité est disponible
    nkentseu::nk_bool hasStock(
        Product product,
        nkentseu::nk_uint32 quantity = 1
    ) const noexcept;

    // Vendre une quantité de marchandises
    nkentseu::nk_bool sell(
        Product product,
        nkentseu::nk_uint32 quantity = 1
    ) noexcept;

    // Ajouter des marchandises au stock
    nkentseu::nk_bool restock(
        Product product,
        nkentseu::nk_uint32 quantity
    ) noexcept;

private:

    // Quantités disponibles pour chaque produit
    nkentseu::nk_uint32 m_water;
    nkentseu::nk_uint32 m_peanuts;
    nkentseu::nk_uint32 m_tissues;
};

#endif
