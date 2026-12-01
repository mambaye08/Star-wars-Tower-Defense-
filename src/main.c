#include "raylib.h"
#include "config.h"
#include "map.h"
#include "unit.h"
#include "card.h"
#include "survival.h"
#include "building.h"
#include "versus.h"

void drawTowerLasers(int x, int y, Unit targets[], int count, float range, Color color)
{
    float towerX = x + TILE_SIZE / 2;
    float towerY = y + TILE_SIZE / 2;

    for (int i = 0; i < count; i++)
    {
        if (targets[i].active == 1)
        {
            float dx = targets[i].x - towerX;
            float dy = targets[i].y - towerY;

            if (dx * dx + dy * dy < range * range)
            {
                DrawLine(towerX, towerY, targets[i].x, targets[i].y, color);
            }
        }
    }
}

void drawMap(Unit enemies[], Unit allies[], float range)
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
                drawTowerLasers(x, y, enemies, MAX_ENEMIES, range, GREEN);
            }

            if (map[row][col] == 4)
            {
                DrawRectangle(x + 12, y + 12, TILE_SIZE - 24, TILE_SIZE - 24, RED);
                drawTowerLasers(x, y, allies, MAX_ALLIES, range, PINK);
            }

            DrawRectangleLines(x, y, TILE_SIZE, TILE_SIZE, DARKGRAY);
        }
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

void drawMenu(void)
{
    DrawText("STAR WARS TOWER DEFENSE", 110, 150, 40, YELLOW);
    DrawText("1 : Mode survie", 270, 280, 30, WHITE);
    DrawText("2 : Mode affrontement", 230, 330, 30, WHITE);
}

int main()
{
    InitWindow(COLS * TILE_SIZE, ROWS * TILE_SIZE + HUD_HEIGHT, "Star Wars Tower Defense");
    SetTargetFPS(60);

    int mode = 0;
    float speed = 100;
    int baseHp = 10;
    float range = 150;
    float damage = 30;
    float energy = 5;
    int selectedCard = -1;

    Unit enemies[MAX_ENEMIES];
    Unit allies[MAX_ALLIES];
    Building buildings[MAX_BUILDINGS];
    Building enemyBuildings[MAX_BUILDINGS];
    Survival survival;
    Versus versus;

    int needReset = 1;

    while (!WindowShouldClose())
    {
        // Remise a zero de la partie
        if (needReset == 1)
        {
            baseHp = 10;
            energy = 5;
            selectedCard = -1;

            for (int i = 0; i < MAX_ENEMIES; i++)
            {
                enemies[i].active = 0;
            }
            for (int i = 0; i < MAX_ALLIES; i++)
            {
                allies[i].active = 0;
            }
            for (int i = 0; i < MAX_BUILDINGS; i++)
            {
                buildings[i].active = 0;
                enemyBuildings[i].active = 0;
            }
            for (int row = 0; row < ROWS; row++)
            {
                for (int col = 0; col < COLS; col++)
                {
                    if (map[row][col] >= 2)
                    {
                        map[row][col] = 0;
                    }
                }
            }

            survival.wave = 1;
            survival.toSpawn = 3;
            survival.spawnTimer = 0;
            survival.pauseTimer = 0;
            survival.kills = 0;

            initVersus(&versus);
            needReset = 0;
        }

        // Menu
        if (mode == 0)
        {
            if (IsKeyPressed(KEY_ONE))
            {
                mode = 1;
            }
            if (IsKeyPressed(KEY_TWO))
            {
                mode = 2;
            }

            BeginDrawing();
            ClearBackground(BLACK);
            drawMenu();
            EndDrawing();
            continue;
        }

        int playerLost = baseHp <= 0;
        int playerWon = mode == 2 && versus.enemyBaseHp <= 0;

        // Logique du jeu
        if (playerLost == 0 && playerWon == 0)
        {
            energy = energy + ENERGY_REGEN * GetFrameTime();
            if (energy > MAX_ENERGY)
            {
                energy = MAX_ENERGY;
            }

            if (mode == 1)
            {
                updateSurvival(enemies, &survival);
            }
            else
            {
                updateAI(&versus, enemyBuildings);
                updateBuildings(enemyBuildings, enemies, MAX_ENEMIES, 1);
            }

            updateBuildings(buildings, allies, MAX_ALLIES, -1);
            unitsFight(allies, MAX_ALLIES, enemies, MAX_ENEMIES);

            // Ennemis
            for (int i = 0; i < MAX_ENEMIES; i++)
            {
                if (enemies[i].active == 1)
                {
                    moveUnit(&enemies[i], speed);
                    towersAttack(&enemies[i], range, damage, 2);

                    if (enemies[i].hp <= 0)
                    {
                        enemies[i].active = 0;
                        survival.kills = survival.kills + 1;
                    }
                    else if (enemies[i].target == WAYPOINT_COUNT)
                    {
                        baseHp = baseHp - 1;
                        enemies[i].active = 0;
                    }
                }
            }

            // Allies
            for (int i = 0; i < MAX_ALLIES; i++)
            {
                if (allies[i].active == 1)
                {
                    moveUnit(&allies[i], speed);
                    towersAttack(&allies[i], range, damage, 4);

                    if (allies[i].hp <= 0)
                    {
                        allies[i].active = 0;
                    }
                    else if (allies[i].target == -1)
                    {
                        if (mode == 2)
                        {
                            versus.enemyBaseHp = versus.enemyBaseHp - 1;
                        }
                        allies[i].active = 0;
                    }
                }
            }

            handleClick(&energy, &selectedCard, buildings);
        }
        else if (IsKeyPressed(KEY_R))
        {
            mode = 0;
            needReset = 1;
        }

        // Affichage
        BeginDrawing();
        ClearBackground(BLACK);
        DrawRectangle(COLS / 2 * TILE_SIZE, 0, COLS / 2 * TILE_SIZE, ROWS * TILE_SIZE, Fade(BLUE, 0.15f));
        if (mode == 2)
        {
            DrawRectangle(0, 0, COLS / 2 * TILE_SIZE, ROWS * TILE_SIZE, Fade(RED, 0.15f));
        }
        drawMap(enemies, allies, range);
        drawBuildings(buildings, DARKGRAY);
        drawBuildings(enemyBuildings, MAROON);

        for (int i = 0; i < MAX_ENEMIES; i++)
        {
            if (enemies[i].active == 1)
            {
                DrawCircle(enemies[i].x, enemies[i].y, 20, RED);
                DrawText(TextFormat("%d", (int)enemies[i].hp), enemies[i].x - 10, enemies[i].y - 40, 20, WHITE);
            }
        }

        for (int i = 0; i < MAX_ALLIES; i++)
        {
            if (allies[i].active == 1)
            {
                DrawCircle(allies[i].x, allies[i].y, 16, unitColor[allies[i].type]);
                DrawText(TextFormat("%d", (int)allies[i].hp), allies[i].x - 10, allies[i].y - 36, 20, unitColor[allies[i].type]);
            }
        }

        drawHud(baseHp, energy, selectedCard);

        if (mode == 1)
        {
            DrawText(TextFormat("Vague %d", survival.wave), COLS * TILE_SIZE - 120, 10, 20, YELLOW);
            if (survival.pauseTimer > 0)
            {
                int remaining = (int)(WAVE_PAUSE - survival.pauseTimer) + 1;
                DrawText(TextFormat("Prochaine vague dans %d", remaining), 250, 250, 30, YELLOW);
            }
            if (playerLost == 1)
            {
                drawGameOver(survival);
            }
        }
        else
        {
            DrawText(TextFormat("Base ennemie : %d", versus.enemyBaseHp), COLS * TILE_SIZE - 220, 10, 20, RED);
            if (playerLost == 1 || playerWon == 1)
            {
                drawVersusEnd(playerWon);
            }
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}