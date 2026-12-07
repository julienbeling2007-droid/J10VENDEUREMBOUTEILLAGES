# EQUIPE — AN2-J10: Les vendeurs des embouteillages

## 2. Répartition des modules

### Membre 1 — Logique du jeu et gestion des données(julien)

Responsable du dossier regles/.

Ses responsabilités :

Programmer les règles générales du jeu.

Gérer les déplacements et les actions des vendeurs.

Gérer les clients et leurs demandes.

Programmer les ventes et les pénalités.

Gérer la caisse commune et le calcul de la monnaie.

Gérer le stock commun et les réapprovisionnements.

Programmer le score, la victoire et la défaite.

Mettre en place le pas de temps fixe.

Participer à la conception de la sauvegarde.

### Membre 2 — Affichage et interface graphique(akoa)

Responsable du dossier ecran/.

Ses responsabilités :

Créer et gérer la fenêtre du jeu avec Nkentseu.

Afficher les vendeurs, les voitures et les clients.

Charger les images et les planches d'animations avec NKImage.

Programmer les animations des personnages et des véhicules.

Afficher les menus, les scores et les informations avec NKFont.

Créer les écrans de victoire, de défaite et de pause.

Participer à la création des réglages du jeu.

### Responsabilités partagées

Dossier reseau/

Définir les échanges entre les deux machines.

Mettre en place la connexion entre l'hôte et le joueur qui rejoint.

Synchroniser les ventes, la caisse et le stock.

Gérer les messages retardés ou perdus.

Mesurer la latence et le volume des données échangées.

Dossier son/

Intégrer la musique d'ambiance.

Ajouter les bruitages de circulation, de klaxon, de vente et de monnaie.

Synchroniser les sons avec les événements du jeu.

Gérer le volume et la coupure du son.

Dossier tests/

Tester les règles du jeu sans fenêtre ni son.

Vérifier le déroulement d'un scénario prédéfini.

Tester l'enregistrement et la restauration d'une partie.

Vérifier que deux copies de la logique restent identiques.

Sauvegarde et performances

Définir le format et la version des sauvegardes.

Tester la récupération après une fermeture brutale.

Mesurer le temps d'image et la mémoire utilisée.

Mesurer les performances du réseau.

## 3. Organisation du travail

Les deux membres travaillent sur le même dépôt GitHub public.

Chaque membre est responsable de son module principal, mais doit participer à l'intégration et aux tests du jeu complet.

Les modifications sont enregistrées sous forme de commits Git identifiables avec l'adresse e-mail personnelle déclarée sur le portail de formation.

Chaque membre doit :

Effectuer au moins un commit utile par semaine.

Pousser régulièrement ses modifications sur GitHub.

Rédiger son journal de bord personnel dans journal/<matricule>.md.

Expliquer et maîtriser le code de son module.

## 4. Règles de collaboration

Communiquer avant de modifier un module principalement géré par l'autre membre.

Utiliser Git pour partager les modifications.

Tester les fonctionnalités avant leur intégration.

Éviter de modifier directement le travail de l'autre sans coordination.

Documenter les décisions techniques dans DECISIONS.md.

Déclarer les ressources externes et les aides utilisées dans CREDITS.md.

## 5. Objectif commun

Les deux membres ont pour objectif de livrer un jeu 2D coopératif complet, fonctionnel, stable et jouable sur deux ordinateurs en réseau local, conformément aux exigences du projet ANI-2053