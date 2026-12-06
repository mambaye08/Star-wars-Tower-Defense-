#ifndef MAP_H
#define MAP_H

#include "raylib.h"
#include "config.h"

typedef struct
{
    int count;
    int col[MAX_WAYPOINTS];
    int row[MAX_WAYPOINTS];
} Lane;

typedef struct
{
    const char *name;
    const char *imagePath;
    int laneCount;
    Lane lanes[MAX_LANES];
    int layout[ROWS][COLS];
} MapInfo;

extern MapInfo maps[MAP_COUNT];

extern int map[ROWS][COLS];
extern Lane lanes[MAX_LANES];
extern int laneCount;

void loadMapTextures(void);
void unloadMapTextures(void);
void loadMap(int index, int flipped);
int nearestLane(int col, int row);
void drawMap(void);
void drawMapPreview(int index, Rectangle dest);

#endif
