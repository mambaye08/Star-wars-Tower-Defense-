#ifndef BUILDING_H
#define BUILDING_H

#include "raylib.h"
#include "config.h"
#include "unit.h"

// Batiments et tours : production d'unites, tirs, ameliorations

typedef struct
{
    int col;        // case
    int row;
    int type;       // numero de la carte
    int level;      // niveau (1 a 3)
    int spec;       // specialisation : 0 aucune, 1 ou 2
    float timer;    // temps avant la prochaine unite
    int aim;        // direction du canon de la tour : 0 haut, 2 droite, 4 bas, 6 gauche
    int active;     // 1 si pose
} Building;

// Stats de l'unite produite par chaque carte (lues dans data/cartes.txt)
extern float unitHp[CARD_COUNT];
extern float unitDamage[CARD_COUNT];
extern float buildingDelay[CARD_COUNT];
extern Color unitColor[CARD_COUNT];

int placeBuilding(Building buildings[], int col, int row, int type);  // pose, renvoie 1 si ok
int findBuilding(Building buildings[], int col, int row);             // indice du batiment, -1 si aucun
const char *specName(int type, int spec);

// Stats selon le niveau et la specialisation
float towerDamage(Building b);
float towerRange(Building b);
float productionDelay(Building b);
float eliteBonus(Building b);

void updateBuildings(Building buildings[], Unit units[], int count, int dir);  // produit les unites quand le timer est fini
void towersAttack(Building towers[], Unit units[], int count);
void loadBuildingTextures(void);
void unloadBuildingTextures(void);
void drawBuildings(Building buildings[], Color background, Color towerColor, int side);  // side : camp, pour choisir les images
void drawLasers(Building towers[], Unit targets[], int count, Color color);

#endif
