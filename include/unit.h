#ifndef UNIT_H
#define UNIT_H

typedef struct
{
    float x;
    float y;
    float hp;
    float maxHp;
    float damage;
    int type;
    int lane;
    int target;
    int dir;
    int fighting;
    int active;
} Unit;

void spawnUnit(Unit *u, int dir, float hp, float damage, int lane);
void resetEnemy(Unit *u);
void moveUnit(Unit *u, float speed);
void unitsFight(Unit a[], int countA, Unit b[], int countB);
void unitsHeal(Unit units[], int count);
int baseDamage(Unit u);

#endif