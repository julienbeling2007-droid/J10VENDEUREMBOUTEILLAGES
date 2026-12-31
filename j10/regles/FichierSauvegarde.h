#ifndef FICHIER_SAUVEGARDE_H
#define FICHIER_SAUVEGARDE_H

#include "Sauvegarde.h"

bool sauverFichier(
    const char* chemin,
    const Inventory& stock,
    const CashRegister& caisse,
    const Player (&joueurs)[2],
    const Client (&clients)[10]
) noexcept;

bool chargerFichier(
    const char* chemin,
    Inventory& stock,
    CashRegister& caisse,
    Player (&joueurs)[2],
    Client (&clients)[10]
) noexcept;

#endif