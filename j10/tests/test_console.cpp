
#include "../regles/inventory.h"
#include "../regles/CashRegister.h"
#include "../regles/Player.h"
#include "../regles/Client.h"
#include "../regles/Sauvegarde.h"
#include "../regles/FichierSauvegarde.h"
#include "NKFileSystem/NkFile.h"

#include <iostream>

// ============================================================
// TEST 1 : SAUVEGARDE ET RESTAURATION EN MEMOIRE
// ============================================================

static bool testSauvegarde()
{
    std::cout << "\n=== TEST SAUVEGARDE EN MEMOIRE ===\n";

    // Préparation du stock et de la caisse
    Inventory stock;
    CashRegister caisse;

    stock.sell(Inventory::Product::Water, 3);
    stock.restock(Inventory::Product::Tissues, 5);

    caisse.deposit(750);

    // Préparation des joueurs
    Player joueurs[2] = {
        Player(1, 100.0f, 200.0f),
        Player(2, 300.0f, 400.0f)
    };

    joueurs[0].setActive(true);
    joueurs[1].setActive(false);

    // Préparation des clients
    Client clients[10] = {};

    clients[0] = Client(
        1,
        150.0f,
        200.0f,
        Inventory::Product::Water,
        2
    );

    clients[1] = Client(
        2,
        250.0f,
        300.0f,
        Inventory::Product::Peanuts,
        3
    );

    // Tableau qui recevra les données sauvegardées
    nkentseu::nk_uint8 octets[SAUVEGARDE_TAILLE];

    // Écriture en mémoire
    if (!ecrirePartie(
        stock,
        caisse,
        joueurs,
        clients,
        octets
    ))
    {
        std::cout << "ECHEC : ecriture en memoire.\n";
        return false;
    }

    // Préparation des objets qui recevront les données
    Inventory stockRelu;
    CashRegister caisseRelue;

    Player joueursRelus[2] = {
        Player(1, 0.0f, 0.0f),
        Player(2, 0.0f, 0.0f)
    };

    Client clientsRelus[10] = {};

    // Lecture en mémoire
    if (!lirePartie(
        octets,
        SAUVEGARDE_TAILLE,
        stockRelu,
        caisseRelue,
        joueursRelus,
        clientsRelus
    ))
    {
        std::cout << "ECHEC : lecture en memoire.\n";
        return false;
    }

    // Vérification du stock et de la caisse
    if (
        stockRelu.getStock(Inventory::Product::Water) != 17 ||
        stockRelu.getStock(Inventory::Product::Peanuts) != 20 ||
        stockRelu.getStock(Inventory::Product::Tissues) != 25 ||
        caisseRelue.getBalance() != 750
    )
    {
        std::cout << "ECHEC : stock ou caisse incorrect.\n";
        return false;
    }

    // Vérification du premier joueur
    if (
        joueursRelus[0].getX() != 100.0f ||
        joueursRelus[0].getY() != 200.0f ||
        !joueursRelus[0].isActive()
    )
    {
        std::cout << "ECHEC : joueur 1 incorrect.\n";
        return false;
    }

    // Vérification du deuxième joueur
    if (
        joueursRelus[1].getX() != 300.0f ||
        joueursRelus[1].getY() != 400.0f ||
        joueursRelus[1].isActive()
    )
    {
        std::cout << "ECHEC : joueur 2 incorrect.\n";
        return false;
    }

    // Vérification du premier client
    if (
        !clientsRelus[0].isPresent() ||
        clientsRelus[0].getId() != 1 ||
        clientsRelus[0].getRequestedProduct() != Inventory::Product::Water ||
        clientsRelus[0].getRequestedQuantity() != 2
    )
    {
        std::cout << "ECHEC : client 1 incorrect.\n";
        return false;
    }

    // Vérification du deuxième client
    if (
        !clientsRelus[1].isPresent() ||
        clientsRelus[1].getId() != 2 ||
        clientsRelus[1].getRequestedProduct() != Inventory::Product::Peanuts ||
        clientsRelus[1].getRequestedQuantity() != 3
    )
    {
        std::cout << "ECHEC : client 2 incorrect.\n";
        return false;
    }

    // Vérification des emplacements de clients restants
    for (nkentseu::nk_uint8 i = 2; i < 10; ++i)
    {
        if (clientsRelus[i].isPresent())
        {
            std::cout << "ECHEC : emplacement client incorrect.\n";
            return false;
        }
    }

    // Test d'une taille incorrecte
    if (lirePartie(
        octets,
        SAUVEGARDE_TAILLE - 1,
        stockRelu,
        caisseRelue,
        joueursRelus,
        clientsRelus
    ))
    {
        std::cout << "ECHEC : taille incorrecte acceptee.\n";
        return false;
    }

    // Test d'une version incorrecte
    octets[4] = 2;

    if (lirePartie(
        octets,
        SAUVEGARDE_TAILLE,
        stockRelu,
        caisseRelue,
        joueursRelus,
        clientsRelus
    ))
    {
        std::cout << "ECHEC : version incorrecte acceptee.\n";
        return false;
    }

    std::cout << "OK : sauvegarde en memoire.\n";

    return true;
}


// ============================================================
// TEST 2 : SAUVEGARDE ET RESTAURATION SUR LE DISQUE
// ============================================================

static bool testSauvegardeFichier()
{
    std::cout << "\n=== TEST SAUVEGARDE SUR DISQUE ===\n";

    const char* chemin = "test_sauvegarde.dat";

    // Préparation du stock et de la caisse
    Inventory stock;
    CashRegister caisse;

    stock.sell(Inventory::Product::Water, 3);
    stock.restock(Inventory::Product::Tissues, 5);

    caisse.deposit(750);

    // Préparation des joueurs
    Player joueurs[2] = {
        Player(1, 100.0f, 200.0f),
        Player(2, 300.0f, 400.0f)
    };

    joueurs[0].setActive(true);
    joueurs[1].setActive(false);

    // Préparation des clients
    Client clients[10] = {};

    clients[0] = Client(
        1,
        150.0f,
        200.0f,
        Inventory::Product::Water,
        2
    );

    clients[1] = Client(
        2,
        250.0f,
        300.0f,
        Inventory::Product::Peanuts,
        3
    );

    // 1. Sauvegarder les données sur le disque
    if (!sauverFichier(
        chemin,
        stock,
        caisse,
        joueurs,
        clients
    ))
    {
        std::cout << "ECHEC : sauvegarde sur disque.\n";
        return false;
    }

    std::cout << "Fichier sauvegarde avec succes.\n";

    // 2. Créer de nouveaux objets pour recevoir les données
    Inventory stockRelu;
    CashRegister caisseRelue;

    Player joueursRelus[2] = {
        Player(1, 0.0f, 0.0f),
        Player(2, 0.0f, 0.0f)
    };

    Client clientsRelus[10] = {};

    // 3. Charger les données depuis le disque
    if (!chargerFichier(
        chemin,
        stockRelu,
        caisseRelue,
        joueursRelus,
        clientsRelus
    ))
    {
        std::cout << "ECHEC : chargement depuis le disque.\n";
        return false;
    }

    std::cout << "Fichier charge avec succes.\n";

    // 4. Vérifier le stock et la caisse
    if (
        stockRelu.getStock(Inventory::Product::Water) != 17 ||
        stockRelu.getStock(Inventory::Product::Peanuts) != 20 ||
        stockRelu.getStock(Inventory::Product::Tissues) != 25 ||
        caisseRelue.getBalance() != 750
    )
    {
        std::cout << "ECHEC : stock ou caisse incorrect.\n";
        return false;
    }

    // 5. Vérifier les joueurs
    if (
        joueursRelus[0].getX() != 100.0f ||
        joueursRelus[0].getY() != 200.0f ||
        !joueursRelus[0].isActive()
    )
    {
        std::cout << "ECHEC : joueur 1 incorrect.\n";
        return false;
    }

    if (
        joueursRelus[1].getX() != 300.0f ||
        joueursRelus[1].getY() != 400.0f ||
        joueursRelus[1].isActive()
    )
    {
        std::cout << "ECHEC : joueur 2 incorrect.\n";
        return false;
    }

    // 6. Vérifier les clients
    if (
        !clientsRelus[0].isPresent() ||
        clientsRelus[0].getId() != 1 ||
        clientsRelus[0].getRequestedProduct() != Inventory::Product::Water ||
        clientsRelus[0].getRequestedQuantity() != 2
    )
    {
        std::cout << "ECHEC : client 1 incorrect.\n";
        return false;
    }

    if (
        !clientsRelus[1].isPresent() ||
        clientsRelus[1].getId() != 2 ||
        clientsRelus[1].getRequestedProduct() != Inventory::Product::Peanuts ||
        clientsRelus[1].getRequestedQuantity() != 3
    )
    {
        std::cout << "ECHEC : client 2 incorrect.\n";
        return false;
    }

    for (nkentseu::nk_uint8 i = 2; i < 10; ++i)
    {
        if (clientsRelus[i].isPresent())
        {
            std::cout << "ECHEC : emplacement client incorrect.\n";
            return false;
        }
    }

    std::cout << "OK : sauvegarde sur disque.\n";

    return true;
}


static bool testRecuperationBackup()
{
    std::cout << "\n=== TEST RECUPERATION BACKUP ===\n";

    const char* chemin = "test_recuperation.dat";

    // Préparer les joueurs
    Player joueurs[2] = {
        Player(1, 100.0f, 200.0f),
        Player(2, 300.0f, 400.0f)
    };

    Client clients[10] = {};

    // ----------------------------------------
    // 1. Première sauvegarde : 20 eaux, 500 FCFA
    // ----------------------------------------

    Inventory stock1;
    CashRegister caisse1;

    caisse1.deposit(500);

    if (!sauverFichier(
        chemin, stock1, caisse1, joueurs, clients))
    {
        std::cout << "ECHEC : premiere sauvegarde.\n";
        return false;
    }

    // ----------------------------------------
    // 2. Deuxième sauvegarde : 10 eaux, 1000 FCFA
    // ----------------------------------------

    Inventory stock2;
    CashRegister caisse2;

    stock2.sell(Inventory::Product::Water, 10);
    caisse2.deposit(1000);

    if (!sauverFichier(
        chemin, stock2, caisse2, joueurs, clients))
    {
        std::cout << "ECHEC : deuxieme sauvegarde.\n";
        return false;
    }

    // À ce stade :
    // fichier principal = 10 eaux, 1000 FCFA
    // fichier .bak = 20 eaux, 500 FCFA

    // ----------------------------------------
    // 3. Corrompre le fichier principal
    // ----------------------------------------

    {
        nkentseu::NkFile fichier(
            chemin,
            nkentseu::NkFileMode::NK_WRITE_BINARY
        );

        if (!fichier.IsOpen())
        {
            std::cout << "ECHEC : ouverture pour corruption.\n";
            return false;
        }

        nkentseu::nk_uint8 octetCorrompu = 255;

        if (fichier.Write(&octetCorrompu, 1) != 1)
        {
            std::cout << "ECHEC : corruption du fichier.\n";
            return false;
        }

        fichier.Flush();
    }

    // ----------------------------------------
    // 4. Essayer de charger la sauvegarde
    // ----------------------------------------

    Inventory stockRelu;
    CashRegister caisseRelue;

    Player joueursRelus[2] = {
        Player(1, 0.0f, 0.0f),
        Player(2, 0.0f, 0.0f)
    };

    Client clientsRelus[10] = {};

    if (!chargerFichier(
        chemin,
        stockRelu,
        caisseRelue,
        joueursRelus,
        clientsRelus))
    {
        std::cout << "ECHEC : restauration du backup.\n";
        return false;
    }

    // ----------------------------------------
    // 5. Vérifier que le backup a été restauré
    // ----------------------------------------

    if (
        stockRelu.getStock(Inventory::Product::Water) != 20 ||
        caisseRelue.getBalance() != 500
    )
    {
        std::cout << "ECHEC : mauvaises donnees restaurees.\n";
        return false;
    }

    std::cout << "OK : recuperation depuis le fichier .bak.\n";

    return true;
}



// ============================================================
// PROGRAMME PRINCIPAL DES TESTS
// ============================================================

int main()
{
    std::cout << "====================================\n";
    std::cout << "    TESTS DU SYSTEME DE SAUVEGARDE\n";
    std::cout << "====================================\n";

    // Test de la sauvegarde en mémoire
    if (!testSauvegarde())
    {
        std::cout << "\nRESULTAT : ECHEC.\n";
        return 1;
    }

    // Test de la sauvegarde sur disque
    if (!testSauvegardeFichier())
    {
        std::cout << "\nRESULTAT : ECHEC.\n";
        return 1;
    }
      if (!testRecuperationBackup())
        return 1;

    std::cout << "\n====================================\n";
    std::cout << " TOUS LES TESTS SONT REUSSIS !\n";
    std::cout << "====================================\n";

    return 0;
}
