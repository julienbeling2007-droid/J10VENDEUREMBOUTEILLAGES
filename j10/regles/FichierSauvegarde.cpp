#include "FichierSauvegarde.h"
#include "NKFileSystem/NkFile.h"

using nkentseu::NkFile;
using nkentseu::NkFileMode;
using nkentseu::NkString;

bool sauverFichier(
    const char* chemin,
    const Inventory& stock,
    const CashRegister& caisse)
{
    NkString temporaire(chemin);
    temporaire += ".tmp";
    NkString secours(chemin);
    secours += ".bak";

    nkentseu::nk_uint8 octets[SAUVEGARDE_TAILLE];
    ecrirePartie(stock, caisse, octets);

    {
        NkFile fichier(temporaire.CStr(), NkFileMode::NK_WRITE_BINARY);
        if (!fichier.IsOpen() ||
            fichier.Write(octets, SAUVEGARDE_TAILLE) != SAUVEGARDE_TAILLE)
            return false;
        fichier.Flush();
    }   // le fichier est fermé ici

    if (NkFile::Exists(chemin))
    {
        if (NkFile::Exists(secours.CStr()) && !NkFile::Delete(secours.CStr()))
            return false;
        if (!NkFile::Move(chemin, secours.CStr()))
            return false;
    }

    return NkFile::Move(temporaire.CStr(), chemin);
}

static bool lireUn(
    const char* chemin, Inventory& stock, CashRegister& caisse)
{
    NkFile fichier(chemin, NkFileMode::NK_READ_BINARY);
    if (!fichier.IsOpen() || fichier.GetSize() != SAUVEGARDE_TAILLE)
        return false;

    nkentseu::nk_uint8 octets[SAUVEGARDE_TAILLE];
    if (fichier.Read(octets, SAUVEGARDE_TAILLE) != SAUVEGARDE_TAILLE)
        return false;

    return lirePartie(octets, SAUVEGARDE_TAILLE, stock, caisse);
}

bool chargerFichier(
    const char* chemin,
    Inventory& stock,
    CashRegister& caisse)
{
    if (lireUn(chemin, stock, caisse))
        return true;

    NkString secours(chemin);
    secours += ".bak";
    return lireUn(secours.CStr(), stock, caisse);
}
