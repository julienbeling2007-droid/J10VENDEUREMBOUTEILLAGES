#ifndef CLIENT_H
#define CLIENT_H

#include "NKCore/NkTypes.h"
#include "inventory.h"

class Client
{
public:
 Client() noexcept;

    Client(
        nkentseu::nk_uint32 id,
        nkentseu::nk_float32 x,
        nkentseu::nk_float32 y,
        Inventory::Product product,
        nkentseu::nk_uint32 quantity
    ) noexcept;

    // Informations du client
    nkentseu::nk_uint32 getId() const noexcept;

    nkentseu::nk_float32 getX() const noexcept;

    nkentseu::nk_float32 getY() const noexcept;

    // Informations sur sa commande
    Inventory::Product getRequestedProduct() const noexcept;

    nkentseu::nk_uint32 getRequestedQuantity() const noexcept;

    // État du client
    nkentseu::nk_bool isPresent() const noexcept;

    void leave() noexcept;

private:

    nkentseu::nk_uint32 m_id;

    nkentseu::nk_float32 m_x;
    nkentseu::nk_float32 m_y;

    Inventory::Product m_product;

    nkentseu::nk_uint32 m_quantity;

    nkentseu::nk_bool m_present;
};

#endif