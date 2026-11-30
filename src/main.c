
#include "raylib.h"
#include "config.h"
#include "map.h"
#include "unit.h"
#include "card.h"
#include "survival.h"

void drawMap(Unit enemies[], float range)
{

    for (int row = 0; row < ROWS; row++)
    {
        for (int col = 0; col < COLS; col++)
        {

            int x = col * TILE_SIZE;
            int y = row * TILE_SIZE;

            if (map[row][col] == 1)
            {
                DrawRectangle(x, y, TILE_SIZE, TILE_SIZE, BROWN);
            }

            if (map[row][col] == 2)
            {
                DrawRectangle(x + 12, y + 12, TILE_SIZE - 24, TILE_SIZE - 24, BLUE);
                float towerX = x + TILE_SIZE / 2;
                float towerY = y + TILE_SIZE / 2;

                for (int i = 0; i < MAX_ENEMIES; i++)
                {
                    if (enemies[i].active == 1)
                    {
                        float dx = enemies[i].x - towerX;
                        float dy = enemies[i].y - towerY;

                        if (dx * dx + dy * dy < range * range)
                        {
                            DrawLine(towerX, towerY, enemies[i].x, enemies[i].y, GREEN);
                            DrawCircleLines(towerX, towerY, range, DARKGREEN);
                        }
                    }
                }
            }

            DrawRectangleLines(x, y, TILE_SIZE, TILE_SIZE, DARKGRAY);
        }
    }

    for (int i = 0; i < WAYPOINT_COUNT; i++)
    {
        int wx = waypointCol[i] * TILE_SIZE + TILE_SIZE / 2;
        int wy = waypointRow[i] * TILE_SIZE + TILE_SIZE / 2;
        DrawCircle(wx, wy, 6, YELLOW);
    }
}

void drawHud(int baseHp, float energy, int selectedCard)
{
    DrawText(TextFormat("PV base : %d", baseHp), 10, 10, 20, WHITE);
    DrawRectangle(10, 40, 200, 20, DARKGRAY);
    DrawRectangle(10, 40, 200 * energy / MAX_ENERGY, 20, PURPLE);
    DrawText(TextFormat("Energy : %d", (int)energy), 220, 40, 20, WHITE);

    for (int i = 0; i < CARD_COUNT; i++)
    {
        int cardX = 10 + i * (CARD_W + 10);
        int cardY = ROWS * TILE_SIZE + 10;

        DrawRectangle(cardX, cardY, CARD_W, CARD_H, DARKGRAY);

        if (i == selectedCard)
        {
            DrawRectangleLines(cardX, cardY, CARD_W, CARD_H, YELLOW);
        }

        DrawText(cardNames[i], cardX + 8, cardY + 10, 18, WHITE);
        DrawText(TextFormat("%d", cardCost[i]), cardX + 8, cardY + 50, 20, PURPLE);
    }
}

int main()
{
    InitWindow(COLS * TILE_SIZE, ROWS * TILE_SIZE + HUD_HEIGHT, "Star Wars Tower Defense");

    float speed = 100;
    int baseHp = 2;
    float range = 150;
    float damage = 30;
    float energy = 5;
    int selectedCard = -1;
    Unit enemies[MAX_ENEMIES];
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        enemies[i].active = 0;
    }
    Survival survival;
    survival.wave = 1;
    survival.toSpawn = 3;
    survival.spawnTimer = 0;
    survival.pauseTimer = 0;
    survival.kills = 0;

    while (!WindowShouldClose())
    {
        if (baseHp > 0)
        {
            energy = energy + ENERGY_REGEN * GetFrameTime();
            if (energy > MAX_ENERGY)
            {
                energy = MAX_ENERGY;
            }

            updateSurvival(enemies, &survival);
            for (int i = 0; i < MAX_ENEMIES; i++)
            {
                if (enemies[i].active == 1)
                {
                    moveEnemy(&enemies[i], speed);
                    towersAttack(&enemies[i], range, damage);

                    if (enemies[i].hp <= 0)
                    {
                        enemies[i].active = 0;
                        survival.kills = survival.kills + 1;
                    }
                    if (enemies[i].target == WAYPOINT_COUNT)
                    {
                        baseHp = baseHp - 1;
                        enemies[i].active = 0;
                    }
                }
            }
        }

        if (baseHp <= 0 && IsKeyPressed(KEY_R))
        {
            baseHp = 10;
            for (int i = 0; i < MAX_ENEMIES; i++)
            {
                enemies[i].active = 0;
            }

            survival.wave = 1;
            survival.toSpawn = 3;
            survival.spawnTimer = 0;
            survival.pauseTimer = 0;
            survival.kills = 0;
        }

        handleClick(&energy, &selectedCard);
        BeginDrawing();
        ClearBackground(BLACK);
        drawMap(enemies, range);
        for (int i = 0; i < MAX_ENEMIES; i++)
        {
            if (enemies[i].active == 1)
            {
                DrawCircle(enemies[i].x, enemies[i].y, 20, RED);
                DrawText(TextFormat("%d", (int)enemies[i].hp), enemies[i].x - 10, enemies[i].y - 40, 20, WHITE);
            }
        }

        drawHud(baseHp, energy, selectedCard);
        DrawText(TextFormat("Vague %d", survival.wave), COLS * TILE_SIZE - 120, 10, 20, YELLOW);
        if (survival.pauseTimer > 0) {
            int remaining = (int)(WAVE_PAUSE - survival.pauseTimer) + 1;
            DrawText(TextFormat("Prochaine vague dans %d", remaining), 250, 250, 30, YELLOW);
        }
        if (baseHp <= 0)
        {
            drawGameOver(survival);
        }
        EndDrawing();
    }
    CloseWindow();
    return 0;
}