#ifndef UNIT_H
#define UNIT_H

typedef struct
{
    float x;
    float y;
    float hp;
    float damage;
    int type;
    int target;
    int dir;
    int fighting;
    int active;
} Unit;

void spawnUnit(Unit *u, int dir, float hp, float damage);
void resetEnemy(Unit *u);
void moveUnit(Unit *u, float speed);
void unitsFight(Unit a[], int countA, Unit b[], int countB);

#endif