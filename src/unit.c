#include "raylib.h"
#include "map.h"
#include "unit.h"

void spawnUnit(Unit *u, int dir, float hp, float damage)
{
    int start;
    if (dir == 1)
    {
        start = 0;
    }
    else
    {
        start = WAYPOINT_COUNT - 1;
    }

    u->x = waypointCol[start] * TILE_SIZE + TILE_SIZE / 2;
    u->y = waypointRow[start] * TILE_SIZE + TILE_SIZE / 2;
    u->target = start + dir;
    u->dir = dir;
    u->hp = hp;
    u->damage = damage;
    u->type = 0;
    u->fighting = 0;
    u->active = 1;
}

void resetEnemy(Unit *u)
{
    spawnUnit(u, 1, 100, 20);
}

void moveUnit(Unit *u, float speed)
{
    if (u->fighting == 1)
    {
        return;
    }

    if (u->target >= 0 && u->target < WAYPOINT_COUNT)
    {
        float targetX = waypointCol[u->target] * TILE_SIZE + TILE_SIZE / 2;
        float targetY = waypointRow[u->target] * TILE_SIZE + TILE_SIZE / 2;
        float step = speed * GetFrameTime();

        if (u->x < targetX)
        {
            u->x = u->x + step;
            if (u->x > targetX)
            {
                u->x = targetX;
            }
        }
        else if (u->x > targetX)
        {
            u->x = u->x - step;
            if (u->x < targetX)
            {
                u->x = targetX;
            }
        }

        if (u->y < targetY)
        {
            u->y = u->y + step;
            if (u->y > targetY)
            {
                u->y = targetY;
            }
        }
        else if (u->y > targetY)
        {
            u->y = u->y - step;
            if (u->y < targetY)
            {
                u->y = targetY;
            }
        }

        if (u->x == targetX && u->y == targetY)
        {
            u->target = u->target + u->dir;
        }
    }
}

void towersAttack(Unit *u, float range, float damage, int towerValue)
{
    for (int row = 0; row < ROWS; row++)
    {
        for (int col = 0; col < COLS; col++)
        {
            if (map[row][col] == towerValue)
            {
                float towerX = col * TILE_SIZE + TILE_SIZE / 2;
                float towerY = row * TILE_SIZE + TILE_SIZE / 2;
                float dx = u->x - towerX;
                float dy = u->y - towerY;

                if (dx * dx + dy * dy < range * range)
                {
                    u->hp = u->hp - damage * GetFrameTime();
                }
            }
        }
    }
}

void unitsFight(Unit a[], int countA, Unit b[], int countB)
{
    for (int i = 0; i < countA; i++)
    {
        a[i].fighting = 0;
    }
    for (int j = 0; j < countB; j++)
    {
        b[j].fighting = 0;
    }

    for (int i = 0; i < countA; i++)
    {
        if (a[i].active == 0)
        {
            continue;
        }

        for (int j = 0; j < countB; j++)
        {
            if (b[j].active == 0)
            {
                continue;
            }

            float dx = a[i].x - b[j].x;
            float dy = a[i].y - b[j].y;

            if (dx * dx + dy * dy < FIGHT_RANGE * FIGHT_RANGE)
            {
                a[i].fighting = 1;
                b[j].fighting = 1;
                a[i].hp = a[i].hp - b[j].damage * GetFrameTime();
                b[j].hp = b[j].hp - a[i].damage * GetFrameTime();
            }
        }
    }
}