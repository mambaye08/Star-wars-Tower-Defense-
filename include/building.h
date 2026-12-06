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
    int level;
    int spec;
    float timer;
    int active;
} Building;

extern float unitHp[CARD_COUNT];
extern float unitDamage[CARD_COUNT];
extern float buildingDelay[CARD_COUNT];
extern Color unitColor[CARD_COUNT];

int placeBuilding(Building buildings[], int col, int row, int type);
int findBuilding(Building buildings[], int col, int row);
const char *specName(int type, int spec);

float towerDamage(Building b);
float towerRange(Building b);
float productionDelay(Building b);
float eliteBonus(Building b);

void updateBuildings(Building buildings[], Unit units[], int count, int dir);
void towersAttack(Building towers[], Unit units[], int count);
void loadBuildingTextures(void);
void unloadBuildingTextures(void);
void drawBuildings(Building buildings[], Color background, Color towerColor, int side);
void drawLasers(Building towers[], Unit targets[], int count, Color color);

#endif
