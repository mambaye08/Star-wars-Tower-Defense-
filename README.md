# Star Wars Tower Defense

Projet de C (2e année, ESGI Paris), réalisé avec la bibliothèque **raylib**.
Équipe : Mambaye SOW et Stephane Francis Duarte Pereira

## Le jeu

Deux bases s'affrontent de chaque côté de la carte. Le joueur choisit son camp (**Rebelles** ou **Empire**), puis pose des bâtiments sur sa moitié de terrain en dépensant de l'énergie, comme des cartes à jouer. Les bâtiments produisent des unités qui avancent sur les chemins et combattent les unités adverses quand elles se croisent. Les tours défendent la base en tirant sur les ennemis à portée.

### Deux modes

- **Survie** : des vagues d'ennemis de plus en plus résistants arrivent. Le but est de tenir le plus de vagues possible.
- **Affrontement** : l'ordinateur pose lui aussi des bâtiments de son côté. Le premier qui détruit la base adverse gagne.

### Les 5 cartes

| Carte | Rôle | Unités (Rebelles / Empire) |
| --- | --- | --- |
| Caserne | Produit des soldats | Han Solo / Stormtrooper |
| Temple | Produit des unités lentes à sortir mais très fortes | Luke / Dark Vador |
| Hangar | Produit des vaisseaux qui volent tout droit vers la base : les unités au sol ne peuvent pas les arrêter, seules les tours le peuvent | X-wing / TIE fighter |
| Tour | Tire sur les ennemis à portée et se tourne vers sa cible | - |
| Atelier | Produit des droïdes qui soignent les unités alliées proches | Droïdes |

L'énergie monte de 1 par seconde, jusqu'à 10 maximum.

### Améliorations

Cliquer sur un de ses bâtiments ouvre le panneau d'amélioration (4 d'énergie, jusqu'au niveau 3). À la première amélioration, on choisit une spécialisation :

- **Tour** : *Laser* (plus de dégâts) ou *Portée* (tire plus loin)
- **Bâtiments** : *Cadence* (produit plus vite) ou *Élite* (unités plus fortes)

### Les maps

Crash Test, Mustafar, Hangar impérial et Tatooine, avec un à trois chemins. Sur certaines maps, les chemins se croisent.

## Commandes

| Action | Touche |
| --- | --- |
| Menus | Clic ou touches 1, 2, 3… |
| Choisir une carte | Clic sur la carte en bas de l'écran |
| Poser un bâtiment | Clic sur une case libre de sa moitié de terrain |
| Améliorer | Clic sur un de ses bâtiments, puis sur un bouton en bas |
| Pause | P |
| Retour au menu (en pause) | Entrée |
| Retour au menu (fin de partie) | R |
| Quitter | Échap |

## Modifier le jeu sans recompiler

Les statistiques des cartes sont lues au lancement dans le fichier `data/cartes.txt` :

```
# nom  pv_unite  degats_unite  delai_production(s)  cout_energie
Caserne 100 30 8  3
Temple  200 60 14 6
...
```

Pour rééquilibrer le jeu, il suffit de modifier ce fichier et de relancer le jeu. Par exemple, baisser les PV des vaisseaux s'ils sont trop forts.

## Compiler et lancer (Windows)

Prérequis : raylib installé dans `C:\raylib` (l'installeur officiel inclut le compilateur gcc).

Depuis le terminal `C:\raylib\w64devkit\w64devkit.exe`, à la racine du projet :

```
make          # compile le jeu
make run      # compile puis lance le jeu
make clean    # supprime l'exécutable
```

Sans make, la commande complète est :

```
gcc src/*.c -o game.exe -Iinclude -I C:/raylib/raylib/src -L C:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./game.exe
```

Le jeu doit être lancé depuis la racine du projet, pour qu'il trouve les dossiers `assets` et `data`.

## Organisation du code

| Fichier | Rôle |
| --- | --- |
| `src/main.c` | Boucle du jeu, menus, affichage de la partie |
| `src/map.c` | Les maps, leurs chemins et les cases constructibles |
| `src/unit.c` | Déplacement, combat et soin des unités |
| `src/building.c` | Production des unités, tirs des tours, améliorations |
| `src/card.c` | Choix des cartes, pose et amélioration des bâtiments |
| `src/sprites.c` | Chargement et animation des sprites |
| `src/stats.c` | Lecture de `data/cartes.txt` |
| `src/survival.c` | Mode survie (vagues) |
| `src/versus.c` | Mode affrontement (l'ordinateur) |
| `include/config.h` | Toutes les constantes du jeu (taille de la grille, PV des bases…) |

Chaque fichier `.c` a son `.h` dans `include/`, avec les structures et les déclarations de fonctions.

## Pistes d'amélioration

- Mode multijoueur 
- Améliorations lues elles aussi depuis un fichier
- Une IA qui améliore ses bâtiments
- D'autres maps et d'autres unités

## Crédits

- Sprites des personnages et des vaisseaux : [The Spriters Resource](https://www.spriters-resource.com/)
- Décors des maps, bâtiments et tours : images générées
- Musiques : morceaux libres de droits trouvés sur YouTube


