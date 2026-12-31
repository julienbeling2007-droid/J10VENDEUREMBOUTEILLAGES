#include "FichierSauvegarde.h"
#include "NKFileSystem/NkFile.h"

using nkentseu::NkFile;
using nkentseu::NkFileMode;
using nkentseu::NkString;
using nkentseu::nk_uint8;

bool sauverFichier(
    const char* chemin,
    const Inventory& stock,
    const CashRegister& caisse,
    const Player (&joueurs)[2],
    const Client (&clients)[10]
) noexcept
{
    if (chemin == nullptr)
        return false;

    NkString temporaire(chemin);
    temporaire += ".tmp";

    NkString secours(chemin);
    secours += ".bak";

    nk_uint8 octets[SAUVEGARDE_TAILLE];

    if (!ecrirePartie(stock, caisse, joueurs, clients, octets))
        return false;

    {
        NkFile fichier(
            temporaire.CStr(),
            NkFileMode::NK_WRITE_BINARY
        );

        if (!fichier.IsOpen())
            return false;

        if (fichier.Write(octets, SAUVEGARDE_TAILLE)
            != SAUVEGARDE_TAILLE)
        {
            return false;
        }

        fichier.Flush();
    }

    if (NkFile::Exists(chemin))
    {
        if (NkFile::Exists(secours.CStr()))
        {
            if (!NkFile::Delete(secours.CStr()))
            {
                NkFile::Delete(temporaire.CStr());
                return false;
            }
        }

        if (!NkFile::Move(chemin, secours.CStr()))
        {
            NkFile::Delete(temporaire.CStr());
            return false;
        }
    }

    if (!NkFile::Move(temporaire.CStr(), chemin))
    {
        if (NkFile::Exists(secours.CStr()) &&
            !NkFile::Exists(chemin))
        {
            NkFile::Move(secours.CStr(), chemin);
        }

        return false;
    }

    return true;
}

static bool lireUnFichier(
    const char* chemin,
    Inventory& stock,
    CashRegister& caisse,
    Player (&joueurs)[2],
    Client (&clients)[10]
) noexcept
{
    NkFile fichier(chemin, NkFileMode::NK_READ_BINARY);

    if (!fichier.IsOpen())
        return false;

    if (fichier.GetSize() != SAUVEGARDE_TAILLE)
        return false;

    nk_uint8 octets[SAUVEGARDE_TAILLE];

    if (fichier.Read(octets, SAUVEGARDE_TAILLE)
        != SAUVEGARDE_TAILLE)
    {
        return false;
    }

    return lirePartie(
        octets,
        SAUVEGARDE_TAILLE,
        stock,
        caisse,
        joueurs,
        clients
    );
}

bool chargerFichier(
    const char* chemin,
    Inventory& stock,
    CashRegister& caisse,
    Player (&joueurs)[2],
    Client (&clients)[10]
) noexcept
{
    if (chemin == nullptr)
        return false;

    if (lireUnFichier(
        chemin, stock, caisse, joueurs, clients))
    {
        return true;
    }

    NkString secours(chemin);
    secours += ".bak";

    return lireUnFichier(
        secours.CStr(),
        stock,
        caisse,
        joueurs,
        clients
    );
}