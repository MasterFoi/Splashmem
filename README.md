# Splashmem IA — V2

**Adao SIMAO & Paulino FOI JUNIOR**

## Présentation

Splashmem IA est un jeu multijoueur en **C** avec rendu **SDL3**. Le moteur fait évoluer jusqu'à **4 joueurs** sur une grille **100 x 100**. Chaque joueur possède un crédit initial de **9000 points** et tente de marquer le plus grand nombre de cases avant l'épuisement des crédits. Les joueurs peuvent être chargés depuis des **bibliothèques dynamiques `.so`** ou, dans la V2, depuis des **fichiers texte `.txt`** décrivant une séquence d'actions.

## Évolutions de la V2

Par rapport à la V1, la V2 ajoute :

- la prise en charge de nouvelles actions : **BOMB**, **FORK**, **CLEAN**, **MUTE** et **SWAP** ;
- la constante `ACTION_NUMBER` dans l'énumération des actions ;
- la prise en charge des **bots texte** (`.txt`) en plus des bots `.so` ;
- de nouveaux états de jeu pour les bombes, les effets temporaires et le clone du fork ;
- un moteur d'exécution capable de faire rejouer au **clone** les mêmes actions que le joueur original ;
- le calcul de l'ennemi le plus proche depuis une position donnée, utile pour les actions du clone.

## Fonctionnalités implémentées dans la V2

### Plateau et moteur

- grille de **100 x 100** ;
- monde torique : si un joueur dépasse un bord, il réapparaît du côté opposé ;
- marquage automatique des cases lors des déplacements ;
- arrêt de la partie lorsque plus aucun joueur n'a de crédits ;
- calcul du score final en comptant les cases possédées par chaque joueur.

### Chargement des joueurs

Le moteur accepte deux types de joueurs :

- **bibliothèque dynamique `.so`** avec une fonction obligatoire `char get_action(void)` ;
- **fichier texte `.txt`** contenant une liste d'actions séparées par des virgules, rejouées en boucle.

### Actions supportées

| Action | Description | Coût |
|---|---|---:|
| `ACTION_STILL` | Ne fait rien | 1 |
| `ACTION_MOVE_L/R/U/D` | Déplacement d'une case | 1 |
| `ACTION_TELEPORT_L/R/U/D` | Téléportation de 8 cases | 2 |
| `ACTION_DASH_L/R/U/D` | Déplacement de 8 cases, case par case | 10 |
| `ACTION_BOMB` | Pose une bombe 3x3 avec explosion différée | 9 |
| `ACTION_FORK` | Crée un clone après 5 tours pour 20 tours | coût variable |
| `ACTION_CLEAN` | Nettoie un carré 7x7 autour de l'acteur | 40 |
| `ACTION_MUTE` | Force l'ennemi le plus proche à colorier en noir | 30 |
| `ACTION_SWAP` | Force l'ennemi le plus proche à colorier avec votre couleur | 35 |

### Détails sur le fork

La V2 gère un **clone** avec les champs `fork_active`, `fork_delay`, `fork_duration`, `fork_x`, `fork_y`, ainsi qu'un état de bombe dédié (`fork_has_bomb`, `fork_bomb_x`, `fork_bomb_y`, `fork_bomb_timer`). Lorsque le fork est actif, le moteur applique un multiplicateur `cost_mult = 2` sur le coût des actions du joueur original. Le clone rejoue ensuite la même action via `apply_action_for_actor(...)` sans repayer directement l'action.

## Structure du projet

- `main.c` : initialisation SDL3, chargement des joueurs `.so` / `.txt`, boucle principale, calcul des scores ;
- `game.c` : logique du jeu, déplacements, coûts, bombes, fork, mute, swap, clean, fin de partie ;
- `render.c` : rendu de la grille et des joueurs ;
- `game_structs.h` : structures `Player`, `Cell`, `GameState` ;
- `actions.h` : codes d'actions et coûts ;
- `bot_example.c`, `bot_scanner.c`, `bot_spiral.c`, `bot_test.c` : exemples de joueurs.

## Compilation et exécution

Le dépôt contient un `Makefile`. Une fois SDL3 installée, la compilation se fait via le Makefile du projet.

Exemple d'exécution attendu par le programme :

```bash
./splash ./p1.so ./p2.so ./p3.so ./p4.so
```

La V2 accepte aussi des bots texte :

```bash
./splash ./splash ./p1.so ./p2.so ./p3.so ./test.txt
```

## Exemples de bots

- `p1.c` : alterne entre déplacements simples, téléportation et dash ;
- `p2.c` : balaie la grille ligne par ligne ;
- `p3.c` : décrit une spirale croissante ;
- `p4.c` : exemple minimal pour tester des séquences d'actions.

## Limites connues de la version actuelle

- le comportement du clone dépend de la logique de validation de l'action du joueur original avant la répétition côté clone.

## Dépendances

- langage **C** ;
- **SDL3** pour l'affichage ;
- chargement dynamique via `dlopen` / `dlsym`.
