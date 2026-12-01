#include "raylib.h"
#include "config.h"
#include "building.h"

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
            buildings[i].timer = 0;
            buildings[i].active = 1;
            return 1;
        }
    }
    return 0;
}

void updateBuildings(Building buildings[], Unit units[], int count, int dir)
{
    for (int i = 0; i < MAX_BUILDINGS; i++)
    {
        if (buildings[i].active == 0)
        {
            continue;
        }

        buildings[i].timer = buildings[i].timer + GetFrameTime();

        if (buildings[i].timer >= buildingDelay[buildings[i].type])
        {
            for (int j = 0; j < count; j++)
            {
                if (units[j].active == 0)
                {
                    int t = buildings[i].type;
                    spawnUnit(&units[j], dir, unitHp[t], unitDamage[t]);
                    units[j].type = t;
                    break;
                }
            }
            buildings[i].timer = 0;
        }
    }
}

void drawBuildings(Building buildings[], Color background)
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

        DrawRectangle(x + 8, y + 8, TILE_SIZE - 16, TILE_SIZE - 16, background);
        DrawRectangleLines(x + 8, y + 8, TILE_SIZE - 16, TILE_SIZE - 16, unitColor[t]);

        float progress = buildings[i].timer / buildingDelay[t];
        DrawRectangle(x + 8, y + TILE_SIZE - 14, (TILE_SIZE - 16) * progress, 4, unitColor[t]);
    }
}