#include "raylib.h"
#include "map.h"
#include "unit.h"

void resetEnemy(Unit *u)
{
    u->hp = 100;
    u->x = waypointCol[0] * TILE_SIZE + TILE_SIZE / 2;
    u->y = waypointRow[0] * TILE_SIZE + TILE_SIZE / 2;
    u->target = 1;
    u -> active = 1;
}

void moveEnemy(Unit *u, float speed)
{
    if (u->target < WAYPOINT_COUNT)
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
            u->target = u->target + 1;
        }
    }
}

void towersAttack(Unit *u, float range, float damage)
{
    for (int row = 0; row < ROWS; row++)
    {
        for (int col = 0; col < COLS; col++)
        {
            if (map[row][col] == 2)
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