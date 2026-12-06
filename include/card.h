#ifndef CARD_MODULE_H
#define CARD_MODULE_H

#include "config.h"
#include "building.h"

extern char cardNames[CARD_COUNT][CARD_NAME_LEN];
extern int cardCost[CARD_COUNT];

void handleClick(float *energy, int *selectedCard, int *selectedBuilding, Building buildings[]);
void drawUpgradePanel(Building buildings[], int selectedBuilding, float energy);

#endif
