#ifndef UNIT_H
#define UNIT_H

// Unites qui marchent sur les chemins (joueur et ordinateur)

typedef struct
{
    float x;        // position
    float y;
    float hp;       // vie
    float maxHp;    // vie max
    float damage;   // degats par seconde
    int type;       // 0 Soldat, 1 Jedi, 2 Vaisseau, 4 Droide
    int lane;       // chemin suivi
    int target;     // prochain waypoint
    int dir;        // 1 avance, -1 recule
    int fighting;   // 1 si en combat
    int active;     // 1 si vivante
} Unit;

void spawnUnit(Unit *u, int dir, float hp, float damage, int lane);  // dir 1 : part du debut du chemin, -1 : de la fin
void resetEnemy(Unit *u);
void moveUnit(Unit *u, float speed);
void unitsFight(Unit a[], int countA, Unit b[], int countB);         // les unites proches se battent (sauf vaisseaux)
void unitsHeal(Unit units[], int count);                             // les droides soignent les allies proches
int baseDamage(Unit u);                                              // degats a la base : 2 pour un vaisseau, 1 sinon

#endif
