# FORMAT.md : la sauvegarde, version 1

21 octets. Les entiers sont sur 32 bits, poids faible en premier.

| Position | Taille | Contenu |
|---|---|---|
| 0 | 4 | signature `J10S` |
| 4 | 1 | version (1) |
| 5 | 4 | stock d'eau |
| 9 | 4 | stock d'arachides |
| 13 | 4 | stock de mouchoirs |
| 17 | 4 | caisse en FCFA |

Une donnée de mauvaise taille, signature ou version est refusée.

Écriture : fichier `.tmp`, puis mise en place ; l’ancienne version reste en `.bak`.

Pas encore fait : la compilation de l’écriture avec le kit, l’essai de fermeture brutale,
les joueurs, les clients, le temps et le score.
