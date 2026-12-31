#include "Client.h"

Client::Client() noexcept
    : m_id(0),
      m_x(0.0f),
      m_y(0.0f),
      m_product(Inventory::Product::Water),
      m_quantity(0),
      m_present(false)
{
}

Client::Client(
    nkentseu::nk_uint32 id,
    nkentseu::nk_float32 x,
    nkentseu::nk_float32 y,
    Inventory::Product product,
    nkentseu::nk_uint32 quantity
) noexcept
    : m_id(id),
      m_x(x),
      m_y(y),
      m_product(product),
      m_quantity(quantity),
      m_present(true)
{
}

nkentseu::nk_uint32 Client::getId() const noexcept
{
    return m_id;
}

nkentseu::nk_float32 Client::getX() const noexcept
{
    return m_x;
}

nkentseu::nk_float32 Client::getY() const noexcept
{
    return m_y;
}

Inventory::Product Client::getRequestedProduct() const noexcept
{
    return m_product;
}

nkentseu::nk_uint32 Client::getRequestedQuantity() const noexcept
{
    return m_quantity;
}

nkentseu::nk_bool Client::isPresent() const noexcept
{
    return m_present;
}

void Client::leave() noexcept
{
    m_present = false;
}