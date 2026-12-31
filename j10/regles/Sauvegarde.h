#ifndef SAUVEGARDE_H
#define SAUVEGARDE_H

#include "NKCore/NkTypes.h"
#include "inventory.h"
#include "CashRegister.h"
#include "Player.h"
#include "Client.h"

constexpr nkentseu::nk_uint32 SAUVEGARDE_TAILLE = 236;
constexpr nkentseu::nk_uint8 SAUVEGARDE_VERSION = 3;

nkentseu::nk_bool ecrirePartie(
    const Inventory& stock,
    const CashRegister& caisse,
    const Player (&joueurs)[2],
    const Client (&clients)[10],
    nkentseu::nk_uint8 (&octets)[SAUVEGARDE_TAILLE]
) noexcept;

nkentseu::nk_bool lirePartie(
    const nkentseu::nk_uint8* octets,
    nkentseu::nk_uint32 taille,
    Inventory& stock,
    CashRegister& caisse,
    Player (&joueurs)[2],
    Client (&clients)[10]
) noexcept;

#endif