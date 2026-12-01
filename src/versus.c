#include "raylib.h"
#include "config.h"
#include "map.h"
#include "card.h"
#include "versus.h"

void initVersus(Versus *v)
{
    v->energy = 5;
    v->timer = 0;
    v->enemyBaseHp = ENEMY_BASE_HP;
}

void updateAI(Versus *v, Building enemyBuildings[])
{
    v->energy = v->energy + ENERGY_REGEN * GetFrameTime();
    if (v->energy > MAX_ENERGY)
    {
        v->energy = MAX_ENERGY;
    }

    v->timer = v->timer + GetFrameTime();
    if (v->timer < AI_DELAY)
    {
        return;
    }
    v->timer = 0;

    int card = GetRandomValue(0, CARD_COUNT - 1);
    if (v->energy < cardCost[card])
    {
        return;
    }

    for (int tries = 0; tries < 20; tries++)
    {
        int col = GetRandomValue(0, COLS / 2 - 1);
        int row = GetRandomValue(0, ROWS - 1);

        if (map[row][col] == 0)
        {
            if (card == 3)
            {
                map[row][col] = 4;
            }
            else
            {
                if (placeBuilding(enemyBuildings, col, row, card) == 0)
                {
                    return;
                }
                map[row][col] = 5;
            }
            v->energy = v->energy - cardCost[card];
            return;
        }
    }
}

void drawVersusEnd(int playerWon)
{
    DrawRectangle(0, 0, COLS * TILE_SIZE, ROWS * TILE_SIZE, Fade(BLACK, 0.7f));
    if (playerWon == 1)
    {
        DrawText("VICTOIRE", 230, 200, 60, GREEN);
    }
    else
    {
        DrawText("DEFAITE", 250, 200, 60, RED);
    }
    DrawText("Appuie sur R pour revenir au menu", 200, 320, 20, WHITE);
}