#ifndef UNIT_H
#define UNIT_H

typedef struct
{
    float x;
    float y;
    float hp;
    int target;
    int active;
} Unit;

void resetEnemy(Unit *u);
void moveEnemy(Unit *u, float speed);
void towersAttack(Unit *u, float range, float damage);

#endif