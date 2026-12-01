#ifndef BUILDING_H
#define BUILDING_H

#include "raylib.h"
#include "config.h"
#include "unit.h"

typedef struct
{
    int col;
    int row;
    int type;
    float timer;
    int active;
} Building;

extern float unitHp[CARD_COUNT];
extern float unitDamage[CARD_COUNT];
extern float buildingDelay[CARD_COUNT];
extern Color unitColor[CARD_COUNT];

int placeBuilding(Building buildings[], int col, int row, int type);
void updateBuildings(Building buildings[], Unit units[], int count, int dir);
void drawBuildings(Building buildings[], Color background);

#endif