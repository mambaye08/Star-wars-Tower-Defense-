# Star Wars Tower Defense — Prototype

Projet de C — 2e année, ESGI Paris
Équipe : Mambaye SOW et DUARTE PEREIRA Stéphane Francis

## Le projet

Jeu de tower defense dans l'univers Star Wars. À terme, le joueur choisit son camp (Jedi ou Sith), et deux bases s'affrontent avec des tours défensives et des bâtiments qui génèrent des unités.

Ce prototype est une **preuve de concept** : il valide la boucle de jeu de base sur laquelle le reste sera construit.

## Ce que montre le prototype

- Une carte en grille avec un chemin
- Un ennemi qui suit le chemin et ses virages jusqu'à la base
- Pose de tours au clic gauche sur une case libre
- Les tours tirent un laser sur l'ennemi quand il est à portée et lui font des dégâts
- L'ennemi détruit réapparaît au début du chemin
- La base perd des points de vie quand un ennemi l'atteint
- Écran de Game Over, et redémarrage avec la touche R

## Commandes

| Action | Touche |
| --- | --- |
| Poser une tour | Clic gauche sur une case noire |
| Recommencer après un Game Over | R |
| Quitter | Échap |

## Compiler et lancer (Windows)

Prérequis : raylib installé dans `C:\raylib` (installeur officiel, qui inclut le compilateur gcc).

Depuis le terminal `C:\raylib\w64devkit\w64devkit.exe`, dans le dossier du projet :

```
gcc main.c -o game.exe -I C:/raylib/raylib/src -L C:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
./game.exe
```

## Prochaines étapes

- Système d'argent (coût des tours, gain par ennemi détruit)
- Plusieurs ennemis en même temps, gérés avec des structures
- Deux bases face à face, bâtiments générateurs d'unités, combat entre unités
- Choix du camp Jedi / Sith
- Améliorations et spécialisations des tours et bâtiments
- Intégration des sprites animés des unités
- Caractéristiques lues depuis des fichiers de configuration
