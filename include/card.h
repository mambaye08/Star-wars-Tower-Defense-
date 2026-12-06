#ifndef CARD_MODULE_H
#define CARD_MODULE_H

#include "config.h"
#include "building.h"

// Cartes du bas de l'ecran et panneau d'amelioration

extern char cardNames[CARD_COUNT][CARD_NAME_LEN];   // noms des cartes
extern int cardCost[CARD_COUNT];                     // couts en energie

void handleClick(float *energy, int *selectedCard, int *selectedBuilding, Building buildings[]);  // choix de carte, pose, selection et amelioration
void drawUpgradePanel(Building buildings[], int selectedBuilding, float energy);

#endif
