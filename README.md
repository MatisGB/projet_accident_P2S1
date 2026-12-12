# BIENVENUE SUR LE PROJET CRASH TECH - CY TECH

Ici, on t'explique tout pour consulter les statistiques d'accidents de la route en moins de 30 secondes !

## LANCEMENT RAPIDE

Ouvre ton terminal Linux dans le dossier du projet et tape :

1. Pour compiler tous les fichiers d'un coup : `make`
2. Pour lancer le programme : `./crashTech MODE fichier.csv`

Le programme attend trois éléments dans cet ordre :

- `./crashTech` : l'exécutable
- `MODE` : le mode choisi (`YEAR_DATA`, `AGE_DATA` ou `CRASH_DATA`)
- `fichier.csv` : le fichier de données à analyser

Exemples :

./crashTech YEAR_DATA cy_crash_tech_small_shuffled.csv
./crashTech AGE_DATA cy_crash_tech_small_shuffled.csv
./crashTech CRASH_DATA cy_crash_tech_big_shuffled.csv


Si tu veux nettoyer les fichiers temporaires après avoir joué : `make clean`

## C'EST QUOI CRASH TECH ?

C'est un programme en C qui lit un fichier CSV d'accidents de la route (de 2005 à 2024) et te permet de l'explorer de trois façons différentes. À toi de choisir le mode :

### YEAR_DATA : les stats d'une année

Tu choisis une année entre 2005 et 2024, et on t'affiche :

- le nombre total d'accidents de cette année
- le nombre de personnes indemnes, tuées, blessées gravement et blessées légèrement

Tu peux ensuite consulter une autre année (réponds `O` pour oui, `N` pour non).

### AGE_DATA : les stats par tranche d'âge

Tu choisis ce que tu veux étudier :

- un genre en général (homme, femme, autre), ou une catégorie en général (conducteur, passager, piéton)
- ou une combinaison précise (par exemple homme-conducteur)

Puis tu donnes la taille d'une tranche d'âge (un nombre entre 1 et 100). On t'affiche pour chaque tranche le pourcentage de personnes concernées par rapport à tout le fichier, puis le total sur l'ensemble des tranches.

### CRASH_DATA : retrouver un accident précis

Tu donnes l'année (entre 2005 et 2024) puis l'identifiant de l'accident. On t'affiche :

- les véhicules impliqués et leur type de trajet (domicile-travail, loisirs, etc.)
- les victimes de chaque véhicule : type (conducteur, passager, piéton), genre, âge et gravité

Tu peux ensuite rechercher un autre accident (réponds `O` pour oui, `N` pour non).

Bon à savoir : si tu tapes une saisie invalide (une lettre à la place d'un nombre, par exemple), le programme ne plante pas, il te repose simplement la question.

## TECHNIQUES

Derrière l'affichage de la console se cachent de vrais algorithmes :

- **YEAR_DATA** : un tableau de structures, avec une case par année (l'année sert directement d'indice), pour retrouver les stats instantanément.
- **AGE_DATA** : une liste chaînée triée par âge croissant, qui permet de regrouper les âges par tranche en un seul parcours.
- **CRASH_DATA** : un arbre AVL, dont la clé est l'année suivie de l'identifiant de l'accident. Grâce aux rotations qui gardent l'arbre équilibré, la recherche d'un accident reste très rapide, même sur le gros fichier. Chaque accident contient la liste de ses véhicules, et chaque véhicule la liste de ses victimes.


## AUTEURS DU PROJET

Ce projet a été réalisé:

- Bayard Cyprien
- Gaston-Breton Mathis

## Bonne exploration et attention aux saisies invalides !
