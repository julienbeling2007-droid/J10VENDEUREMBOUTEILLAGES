# FICHE DU JEU — AN2-J10
## Les vendeurs des embouteillages

### 1. Présentation du jeu

**Les vendeurs des embouteillages** est un jeu vidéo 2D coopératif dans lequel deux joueurs incarnent des vendeurs ambulants installés à un grand carrefour.

Pendant les arrêts des véhicules au feu rouge, les deux vendeurs proposent leurs produits aux automobilistes. Le premier vend de l'eau fraîche et le second vend des arachides et des mouchoirs.

Les deux joueurs travaillent ensemble. Ils partagent une caisse commune et un stock commun de marchandises. Leur objectif est de réaliser la meilleure recette possible avant la fin de la journée.

Le jeu se déroule sur deux ordinateurs connectés en réseau local.

### 2. Objectif du jeu

Les deux vendeurs doivent atteindre ensemble un objectif de recette fixé au début de la partie, avant la fin de la journée.

Pour y parvenir, ils doivent :
- Répondre rapidement aux demandes des clients.
- Vendre les bons produits aux automobilistes.
- Encaisser correctement les paiements.
- Rendre la monnaie exacte.
- Gérer intelligemment le stock commun.
- Se réapprovisionner chez le grossiste lorsque les marchandises diminuent.
- Coopérer pour éviter les pertes d'argent et les clients impatients.

### 3. Les personnages

**Joueur 1 : vendeur d'eau fraîche**

Il est responsable de la vente des bouteilles d'eau fraîche. Il doit surveiller les demandes des clients et gérer les bouteilles disponibles dans le stock commun.

**Joueur 2 : vendeur d'arachides et de mouchoirs**

Il est responsable de la vente des arachides et des mouchoirs. Il doit répondre aux commandes des automobilistes et gérer les quantités disponibles.

Les deux personnages peuvent se déplacer dans leur zone de vente et rejoindre le grossiste pour récupérer des marchandises.

### 4. Les règles du jeu

1. La partie commence avec un stock initial et une caisse commune.
2. Les clients apparaissent au niveau des voitures arrêtées au feu rouge.
3. Chaque client exprime un besoin précis : eau, arachides ou mouchoirs.
4. Le vendeur concerné doit répondre à la demande avant que le client ne perde patience.
5. Le joueur encaisse le billet du client et rend la monnaie si nécessaire.
6. Toute vente correctement effectuée augmente la caisse commune.
7. Une erreur de produit, une mauvaise monnaie ou un client trop impatient peut entraîner une pénalité.
8. Les deux joueurs utilisent le même stock et la même caisse. Toute modification effectuée par un joueur doit être immédiatement prise en compte par l'autre.
9. Lorsque le stock devient insuffisant, un joueur peut se rendre chez le grossiste pour acheter de nouvelles marchandises. Pendant ce déplacement, il ne peut pas servir les clients.
10. Le feu rouge permet aux vendeurs de servir les automobilistes. Le feu vert provoque le départ des voitures et met fin aux possibilités de vente pour les clients concernés.
11. Un décompte sonore annonce le changement du feu. Les moteurs des véhicules deviennent plus bruyants juste avant le passage au vert.
12. La partie se termine lorsque la journée est terminée ou lorsque les conditions de fin de partie sont atteintes.

### 5. Gestion de la caisse et du stock

La caisse est commune aux deux joueurs. Elle contient l'argent gagné pendant les ventes et sert également à payer les réapprovisionnements.

Le stock est également partagé. Chaque vente diminue la quantité correspondante. Chaque réapprovisionnement augmente la quantité disponible.

Les opérations financières doivent être synchronisées afin que deux ventes effectuées presque simultanément ne provoquent ni perte ni création artificielle d'argent.

### 6. Conditions de victoire

Les deux joueurs gagnent ensemble lorsqu'ils atteignent ou dépassent l'objectif de recette fixé avant la fin de la journée, tout en respectant les conditions de réussite prévues.

### 7. Conditions de défaite

Les deux joueurs perdent ensemble lorsque :
- La journée se termine sans atteindre l'objectif de recette.
- La caisse commune devient insuffisante pour poursuivre l'activité, si cette condition est activée dans les règles.
- Une condition d'échec générale définie par le jeu est atteinte.

### 8. Mode multijoueur

Le jeu est exclusivement coopératif à deux joueurs sur deux machines différentes.

- Le premier joueur héberge la partie.
- Le deuxième joueur rejoint la partie en utilisant l'adresse réseau de l'hôte.
- Les deux joueurs partagent le même état de jeu.
- La caisse, le stock, les ventes et les événements importants sont synchronisés.
- Le système réseau doit empêcher les incohérences lorsqu'une communication est retardée ou qu'un message est perdu.

### 9. Éléments visuels et sonores

Le jeu comporte au minimum :
- Trois animations : vendeur au repos, vendeur en déplacement et vendeur en train de vendre.
- Des voitures animées et des clients qui appellent, tendent leur billet ou s'impatientent.
- Un feu tricolore animé.
- Une interface affichant la recette, le stock, la caisse et le temps restant.
- Une musique d'ambiance.
- Des bruitages de klaxon, de circulation, de monnaie, de vente et de changement du feu.

### 10. Sauvegarde

Le jeu permet d'enregistrer la progression de la partie, notamment la caisse commune, les stocks, le temps restant et les paramètres.

Les joueurs peuvent reprendre une partie sauvegardée. Le format de sauvegarde possède un numéro de version.