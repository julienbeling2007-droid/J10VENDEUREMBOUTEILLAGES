#ifndef SAUVEGARDE_H
#define SAUVEGARDE_H

#include "NKCore/NkTypes.h"
#include "inventory.h"
#include "CashRegister.h"

// "J10S" (4 octets) + version (1 octet) + 4 entiers de 32 bits
constexpr nkentseu::nk_uint32 SAUVEGARDE_TAILLE = 21;
constexpr nkentseu::nk_uint8 SAUVEGARDE_VERSION = 1;

void ecrirePartie(
    const Inventory& stock,
    const CashRegister& caisse,
    nkentseu::nk_uint8 (&octets)[SAUVEGARDE_TAILLE]
) noexcept;

// Retourne false, sans rien modifier, si les données sont refusées
nkentseu::nk_bool lirePartie(
    const nkentseu::nk_uint8* octets,
    nkentseu::nk_uint32 taille,
    Inventory& stock,
    CashRegister& caisse
) noexcept;

#endif
