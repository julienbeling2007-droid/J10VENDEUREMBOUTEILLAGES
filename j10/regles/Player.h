
#ifndef PLAYER_H
#define PLAYER_H

#include "NKCore/NkTypes.h"

class Player
{
public:

    // Constructeur
    Player(
        nkentseu::nk_uint8 id,
        nkentseu::nk_float32 x,
        nkentseu::nk_float32 y
    ) noexcept;

    // Consulter l'identifiant
    nkentseu::nk_uint8 getId() const noexcept;

    // Consulter la position horizontale
    nkentseu::nk_float32 getX() const noexcept;

    // Consulter la position verticale
    nkentseu::nk_float32 getY() const noexcept;

    // Déplacer le vendeur
    void move(
        nkentseu::nk_float32 deltaX,
        nkentseu::nk_float32 deltaY
    ) noexcept;

    // Modifier directement sa position
    void setPosition(
        nkentseu::nk_float32 x,
        nkentseu::nk_float32 y
    ) noexcept;

    // Consulter son état
    nkentseu::nk_bool isActive() const noexcept;

    // Activer ou désactiver le vendeur
    void setActive(nkentseu::nk_bool active) noexcept;

private:

    nkentseu::nk_uint8 m_id;

    nkentseu::nk_float32 m_x;
    nkentseu::nk_float32 m_y;

    nkentseu::nk_bool m_active;
};

#endif
