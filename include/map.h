#ifndef MAP_H
#define MAP_H

#include "raylib.h"
#include "config.h"

// Maps : decor, chemins et cases constructibles
// Valeurs du tableau map : 0 vide, 1 chemin, 3 batiment joueur, 5 batiment ordinateur, 9 interdit

typedef struct
{
    int count;                  // nombre de waypoints
    int col[MAX_WAYPOINTS];     // colonnes des waypoints
    int row[MAX_WAYPOINTS];     // lignes des waypoints
} Lane;

typedef struct
{
    const char *name;           // nom affiche
    const char *imagePath;      // image de fond (NULL si aucune)
    int laneCount;              // nombre de chemins
    Lane lanes[MAX_LANES];      // les chemins
    int layout[ROWS][COLS];     // 0 constructible, 9 interdit
} MapInfo;

extern MapInfo maps[MAP_COUNT];     // toutes les maps

extern int map[ROWS][COLS];         // map en cours de partie
extern Lane lanes[MAX_LANES];       // chemins de la map en cours
extern int laneCount;

void loadMapTextures(void);
void unloadMapTextures(void);
void loadMap(int index, int flipped);           // prepare une map (flipped = 1 : en miroir)
int nearestLane(int col, int row);              // chemin le plus proche d'une case
void drawMap(void);
void drawMapPreview(int index, Rectangle dest);

#endif
