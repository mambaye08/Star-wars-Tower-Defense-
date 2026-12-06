#ifndef CONFIG_H
#define CONFIG_H

// Reglages du jeu, utilises par tous les fichiers

// Carte et fenetre
#define TILE_SIZE 48        // taille d'une case en pixels
#define COLS 27             // nombre de colonnes
#define ROWS 9              // nombre de lignes
#define MAX_WAYPOINTS 16    // points max par chemin
#define MAX_LANES 3         // chemins max par map
#define MAP_COUNT 4         // nombre de maps
#define HUD_HEIGHT 100      // hauteur du bandeau du bas

// Energie
#define MAX_ENERGY 10
#define ENERGY_REGEN 1.0f   // energie gagnee par seconde

// Cartes
#define CARD_COUNT 5
#define CARD_W 80
#define CARD_H 80
#define CARD_NAME_LEN 16    // taille max d'un nom de carte

// Unites et batiments
#define MAX_ENEMIES 20
#define MAX_ALLIES 20
#define MAX_BUILDINGS 20
#define FIGHT_RANGE 40      // distance de combat en pixels

// Types de cartes
#define SHIP_TYPE 2         // vaisseau
#define TOWER_TYPE 3        // tour
#define DROID_TYPE 4        // droide

// Camps
#define SIDE_JEDI 0
#define SIDE_SITH 1

// Bases
#define BASE_HP 10
#define ENEMY_BASE_HP 10

// Mode survie
#define SPAWN_DELAY 2.0f    // secondes entre deux ennemis
#define WAVE_PAUSE 5.0f     // pause entre deux vagues

// Ordinateur
#define AI_DELAY 3.0f       // secondes entre deux actions

// Tours
#define TOWER_DAMAGE 30     // degats par seconde
#define TOWER_RANGE 150     // portee en pixels

// Droides
#define HEAL_RANGE 80       // portee du soin en pixels
#define HEAL_PER_SECOND 15  // vie rendue par seconde

// Ameliorations
#define UPGRADE_COST 4
#define MAX_LEVEL 3

#endif
