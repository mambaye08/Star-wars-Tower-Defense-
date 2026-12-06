#ifndef SURVIVAL_H
#define SURVIVAL_H

#include "unit.h"

// Mode survie : vagues d'ennemis de plus en plus fortes

typedef struct
{
    int wave;           // numero de la vague
    int toSpawn;        // ennemis restant a faire apparaitre
    float spawnTimer;   // temps depuis le dernier ennemi
    float pauseTimer;   // temps de pause entre deux vagues
    int kills;          // ennemis detruits
} Survival;

void updateSurvival(Unit enemies[], Survival *s);   // fait apparaitre les ennemis et lance la vague suivante
void drawGameOver(Survival s);

#endif
