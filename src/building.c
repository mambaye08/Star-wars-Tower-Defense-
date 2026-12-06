#include "raylib.h"
#include "config.h"
#include "building.h"
#include "map.h"

float unitHp[CARD_COUNT] = {100, 200, 150, 0, 80};
float unitDamage[CARD_COUNT] = {30, 60, 50, 0, 20};
float buildingDelay[CARD_COUNT] = {4, 8, 7, 0, 3};
Color unitColor[CARD_COUNT] = {SKYBLUE, GREEN, ORANGE, BLANK, LIGHTGRAY};

int placeBuilding(Building buildings[], int col, int row, int type)
{
    for (int i = 0; i < MAX_BUILDINGS; i++)
    {
        if (buildings[i].active == 0)
        {
            buildings[i].col = col;
            buildings[i].row = row;
            buildings[i].type = type;
            buildings[i].level = 1;
            buildings[i].spec = 0;
            buildings[i].timer = 0;
            buildings[i].active = 1;
            return 1;
        }
    }
    return 0;
}

int findBuilding(Building buildings[], int col, int row)
{
    for (int i = 0; i < MAX_BUILDINGS; i++)
    {
        if (buildings[i].active == 1 && buildings[i].col == col && buildings[i].row == row)
        {
            return i;
        }
    }
    return -1;
}

const char *specName(int type, int spec)
{
    if (type == TOWER_TYPE)
    {
        if (spec == 1)
        {
            return "Laser";
        }
        return "Portee";
    }

    if (spec == 1)
    {
        return "Cadence";
    }
    return "Elite";
}

// Statistiques selon le niveau et la specialisation
float towerDamage(Building b)
{
    if (b.spec == 1)
    {
        return TOWER_DAMAGE * b.level;
    }
    return TOWER_DAMAGE;
}

float towerRange(Building b)
{
    if (b.spec == 2)
    {
        return TOWER_RANGE * (1 + 0.3f * (b.level - 1));
    }
    return TOWER_RANGE;
}

float productionDelay(Building b)
{
    if (b.spec == 1)
    {
        return buildingDelay[b.type] / (1 + 0.5f * (b.level - 1));
    }
    return buildingDelay[b.type];
}

float eliteBonus(Building b)
{
    if (b.spec == 2)
    {
        return 1 + 0.5f * (b.level - 1);
    }
    return 1;
}

void updateBuildings(Building buildings[], Unit units[], int count, int dir)
{
    for (int i = 0; i < MAX_BUILDINGS; i++)
    {
        if (buildings[i].active == 0 || buildings[i].type == TOWER_TYPE)
        {
            continue;
        }

        buildings[i].timer = buildings[i].timer + GetFrameTime();

        if (buildings[i].timer >= productionDelay(buildings[i]))
        {
            for (int j = 0; j < count; j++)
            {
                if (units[j].active == 0)
                {
                    int t = buildings[i].type;
                    float bonus = eliteBonus(buildings[i]);
                    int lane = nearestLane(buildings[i].col, buildings[i].row);
                    spawnUnit(&units[j], dir, unitHp[t] * bonus, unitDamage[t] * bonus, lane);
                    units[j].type = t;
                    break;
                }
            }
            buildings[i].timer = 0;
        }
    }
}

void towersAttack(Building towers[], Unit units[], int count)
{
    for (int i = 0; i < MAX_BUILDINGS; i++)
    {
        if (towers[i].active == 0 || towers[i].type != TOWER_TYPE)
        {
            continue;
        }

        float towerX = towers[i].col * TILE_SIZE + TILE_SIZE / 2;
        float towerY = towers[i].row * TILE_SIZE + TILE_SIZE / 2;
        float range = towerRange(towers[i]);

        for (int j = 0; j < count; j++)
        {
            if (units[j].active == 0)
            {
                continue;
            }

            float dx = units[j].x - towerX;
            float dy = units[j].y - towerY;

            if (dx * dx + dy * dy < range * range)
            {
                units[j].hp = units[j].hp - towerDamage(towers[i]) * GetFrameTime();
            }
        }
    }
}

void drawBuildings(Building buildings[], Color background, Color towerColor)
{
    for (int i = 0; i < MAX_BUILDINGS; i++)
    {
        if (buildings[i].active == 0)
        {
            continue;
        }

        int x = buildings[i].col * TILE_SIZE;
        int y = buildings[i].row * TILE_SIZE;
        int t = buildings[i].type;

        if (t == TOWER_TYPE)
        {
            DrawRectangle(x + 8, y + 8, TILE_SIZE - 16, TILE_SIZE - 16, towerColor);
        }
        else
        {
            DrawRectangle(x + 4, y + 4, TILE_SIZE - 8, TILE_SIZE - 8, background);
            DrawRectangleLines(x + 4, y + 4, TILE_SIZE - 8, TILE_SIZE - 8, unitColor[t]);

            float progress = buildings[i].timer / productionDelay(buildings[i]);
            DrawRectangle(x + 4, y + TILE_SIZE - 9, (TILE_SIZE - 8) * progress, 4, unitColor[t]);
        }

        if (buildings[i].level > 1)
        {
            DrawText(TextFormat("%d", buildings[i].level), x + 6, y + 4, 16, YELLOW);
        }
    }
}

void drawLasers(Building towers[], Unit targets[], int count, Color color)
{
    for (int i = 0; i < MAX_BUILDINGS; i++)
    {
        if (towers[i].active == 0 || towers[i].type != TOWER_TYPE)
        {
            continue;
        }

        float towerX = towers[i].col * TILE_SIZE + TILE_SIZE / 2;
        float towerY = towers[i].row * TILE_SIZE + TILE_SIZE / 2;
        float range = towerRange(towers[i]);

        for (int j = 0; j < count; j++)
        {
            if (targets[j].active == 0)
            {
                continue;
            }

            float dx = targets[j].x - towerX;
            float dy = targets[j].y - towerY;

            if (dx * dx + dy * dy < range * range)
            {
                DrawLine(towerX, towerY, targets[j].x, targets[j].y, color);
            }
        }
    }
}
