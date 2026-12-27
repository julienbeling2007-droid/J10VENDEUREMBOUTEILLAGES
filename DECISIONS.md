# DECISIONS.md

## Décision 1 — Choix du mode multijoueur

**Date :** 30 novembre 2026 – 6 décembre 2026  
**Sujet :** Choix du mode de connexion entre les deux joueurs.

### 1. Problème rencontré

Notre jeu « Les vendeurs des embouteillages » est un jeu coopératif destiné à deux joueurs. Chaque joueur incarne un vendeur ambulant et les deux joueurs doivent participer à la même partie.

Ils doivent pouvoir partager les informations importantes du jeu, notamment :
- La caisse commune.
- Le stock des produits.
- Les ventes effectuées.
- Les commandes des clients.
- L'état de la partie et du feu de circulation.

Nous devons donc choisir un mode de communication permettant aux deux joueurs de jouer ensemble.

### 2. Solutions envisagées

**Solution A : jeu sur un seul ordinateur**

Les deux joueurs utilisent le même ordinateur pour jouer. Cette solution est plus simple à mettre en place, mais elle ne permet pas à chaque joueur d'utiliser sa propre machine.

**Solution B : jeu en réseau local (LAN)**

Chaque joueur utilise son propre ordinateur. Les deux ordinateurs sont connectés au même réseau local et communiquent grâce au système réseau du moteur Nkentseu.

### 3. Décision prise

Nous choisissons la solution B : le jeu en réseau local (LAN).

Un joueur hébergera la partie et l'autre rejoindra cette partie en utilisant l'adresse réseau de l'ordinateur hôte.

### 4. Justification du choix

Nous avons choisi le réseau local parce que :
- Chaque membre peut jouer depuis son propre ordinateur.
- Ce mode correspond au fonctionnement coopératif attendu pour notre jeu.
- Les deux joueurs peuvent réaliser des ventes et interagir simultanément.
- Il permet de travailler sur la synchronisation des données partagées, notamment la caisse et le stock communs.
- Il nous permet de mettre en pratique les fonctionnalités réseau du moteur Nkentseu.

### 5. Conséquences techniques

Nous devrons mettre en place :
- Un système permettant d'héberger et de rejoindre une partie.
- Une communication entre les deux ordinateurs avec NKNetwork.
- Une synchronisation de la caisse et du stock communs.
- Une gestion des ventes simultanées pour éviter les erreurs dans les montants et les quantités.
- Un mécanisme permettant de maintenir un état cohérent de la partie lorsque des messages réseau sont retardés ou perdus.

Nous prévoyons de tester le fonctionnement du jeu sur deux ordinateurs connectés au même réseau local.

### 6. Conclusion

Le choix du réseau local est retenu pour permettre aux deux vendeurs de collaborer sur deux machines différentes tout en partageant le même univers de jeu.


## Décision : écriture de la sauvegarde (semaine du 21 au 27 décembre)

**Date :** 27 décembre 2026
**Problème :** si le jeu est fermé brutalement pendant l'écriture,
le fichier de sauvegarde peut rester incomplet et illisible.

**Option A :** écrire directement dans le fichier de sauvegarde.
Simple, mais une coupure peut détruire l'ancienne sauvegarde.

**Option B :** écrire un fichier temporaire, puis remplacer
l'ancienne sauvegarde par ce fichier une fois l'écriture finie.
Un peu plus de code, mais l'ancienne version reste disponible
pendant l'écriture.

**Choix :** option B.
**Raison :** le sujet demande de ne pas perdre plus que les
dernières secondes de jeu après une fermeture brutale.
**État :** décision prise, code et essai encore à faire.