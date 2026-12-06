#ifndef VERSUS_H
#define VERSUS_H

#include "building.h"

// Mode affrontement contre l'ordinateur

typedef struct
{
    float energy;       // energie de l'ordinateur
    float timer;        // temps avant sa prochaine action
    int enemyBaseHp;    // vie de sa base
} Versus;

void initVersus(Versus *v);
void updateAI(Versus *v, Building enemyBuildings[]);    // l'ordinateur pose une carte au hasard sur sa moitie
void drawVersusEnd(int playerWon);

#endif
