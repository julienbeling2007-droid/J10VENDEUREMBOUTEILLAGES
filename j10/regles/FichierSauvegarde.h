#ifndef FICHIER_SAUVEGARDE_H
#define FICHIER_SAUVEGARDE_H

#include "Sauvegarde.h"

// Écrit la partie dans un fichier temporaire, puis le met en place.
// L'ancienne sauvegarde est gardée sous <chemin>.bak
bool sauverFichier(
    const char* chemin,
    const Inventory& stock,
    const CashRegister& caisse
);

// Lit <chemin>, ou à défaut <chemin>.bak
bool chargerFichier(
    const char* chemin,
    Inventory& stock,
    CashRegister& caisse
);

#endif
