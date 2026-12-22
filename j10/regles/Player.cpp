
#include "Player.h"

Player::Player(
    nkentseu::nk_uint8 id,
    nkentseu::nk_float32 x,
    nkentseu::nk_float32 y
) noexcept
    : m_id(id),
      m_x(x),
      m_y(y),
      m_active(true)
{
}

nkentseu::nk_uint8 Player::getId() const noexcept
{
    return m_id;
}

nkentseu::nk_float32 Player::getX() const noexcept
{
    return m_x;
}

nkentseu::nk_float32 Player::getY() const noexcept
{
    return m_y;
}

void Player::move(
    nkentseu::nk_float32 deltaX,
    nkentseu::nk_float32 deltaY
) noexcept
{
    if (!m_active)
        return;

    m_x += deltaX;
    m_y += deltaY;
}

void Player::setPosition(
    nkentseu::nk_float32 x,
    nkentseu::nk_float32 y
) noexcept
{
    m_x = x;
    m_y = y;
}

nkentseu::nk_bool Player::isActive() const noexcept
{
    return m_active;
}

void Player::setActive(nkentseu::nk_bool active) noexcept
{
    m_active = active;
}
