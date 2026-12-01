#ifndef VERSUS_H
#define VERSUS_H

#include "building.h"

typedef struct
{
    float energy;
    float timer;
    int enemyBaseHp;
} Versus;

void initVersus(Versus *v);
void updateAI(Versus *v, Building enemyBuildings[]);
void drawVersusEnd(int playerWon);

#endif