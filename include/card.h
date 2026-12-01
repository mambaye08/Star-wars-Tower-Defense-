#ifndef CARD_MODULE_H
#define CARD_MODULE_H

#include "config.h"
#include "building.h"

extern const char *cardNames[CARD_COUNT];
extern int cardCost[CARD_COUNT];

void handleClick(float *energy, int *selectedCard, Building buildings[]);

#endif