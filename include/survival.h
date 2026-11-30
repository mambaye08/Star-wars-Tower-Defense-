#ifndef SURVIVAL_H
#define SURVIVAL_H

#include "unit.h"
typedef struct
{
    int wave;
    int toSpawn;
    float spawnTimer;
    float pauseTimer;
    int kills;
} Survival;

void updateSurvival(Unit enemies[], Survival *s);
void drawGameOver(Survival s);
#endif