#include "raylib.h"
#include "config.h"
#include "map.h"
#include "unit.h"
#include "card.h"
#include "survival.h"
#include "building.h"
#include "versus.h"
#include "stats.h"
#include "sprites.h"

void drawBaseBar(int x, int y, const char *name, int hp, int maxHp, Color color)
{
    int width = 300;
    int height = 22;
    float ratio = (float)hp / maxHp;
    if (ratio < 0)
    {
        ratio = 0;
    }

    DrawRectangle(x, y, width, height, Fade(BLACK, 0.6f));
    DrawRectangle(x, y, width * ratio, height, color);
    DrawRectangleLines(x, y, width, height, WHITE);
    DrawText(TextFormat("%s : %d / %d", name, hp, maxHp), x + 8, y + 3, 18, WHITE);
}

void drawHud(float energy, int selectedCard)
{
    // Barre d'energie, dans le bandeau du bas a droite
    int barX = COLS * TILE_SIZE - 320;
    int barY = ROWS * TILE_SIZE + 40;
    DrawText(TextFormat("Energie : %d / %d", (int)energy, MAX_ENERGY), barX, barY - 28, 20, WHITE);
    DrawRectangle(barX, barY, 300, 22, DARKGRAY);
    DrawRectangle(barX, barY, 300 * energy / MAX_ENERGY, 22, PURPLE);
    DrawRectangleLines(barX, barY, 300, 22, WHITE);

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

void drawCentered(const char *text, int y, int size, Color color)
{
    DrawText(text, (COLS * TILE_SIZE - MeasureText(text, size)) / 2, y, size, color);
}

void drawMenu(void)
{
    drawCentered("STAR WARS TOWER DEFENSE", 120, 40, YELLOW);
    drawCentered("1 : Mode survie", 230, 30, WHITE);
    drawCentered("2 : Mode affrontement", 280, 30, WHITE);
    drawCentered("Echap : quitter", 380, 20, GRAY);
}

void drawPause(void)
{
    DrawRectangle(0, 0, COLS * TILE_SIZE, ROWS * TILE_SIZE + HUD_HEIGHT, Fade(BLACK, 0.7f));
    drawCentered("PAUSE", 110, 60, YELLOW);
    drawCentered("P : reprendre", 220, 30, WHITE);
    drawCentered("Entree : retour au menu", 270, 30, WHITE);
}

void drawMapMenu(void)
{
    drawCentered("CHOISIS LA MAP", 100, 40, YELLOW);
    for (int i = 0; i < MAP_COUNT; i++)
    {
        drawCentered(TextFormat("%d : %s", i + 1, maps[i].name), 200 + i * 50, 30, WHITE);
    }
}

int main()
{
    InitWindow(COLS * TILE_SIZE, ROWS * TILE_SIZE + HUD_HEIGHT, "Star Wars Tower Defense");
    InitAudioDevice();
    Sound selectSound = LoadSound("assets/sons/select_court.wav");

    SetTargetFPS(60);
    loadMapTextures();
    loadSprites();
    loadBuildingTextures();
    loadStats("data/cartes.txt");

    int mode = 0;
    int mapChosen = 0;
    float speed = 100;
    int baseHp = BASE_HP;
    float energy = 5;
    int selectedCard = -1;
    int selectedBuilding = -1;

    Unit enemies[MAX_ENEMIES];
    Unit allies[MAX_ALLIES];
    Building buildings[MAX_BUILDINGS];
    Building enemyBuildings[MAX_BUILDINGS];
    Survival survival;
    Versus versus;

    int needReset = 1;
    int paused = 0;

    while (!WindowShouldClose())
    {
        // Remise a zero de la partie
        if (needReset == 1)
        {
            baseHp = BASE_HP;
            energy = 5;
            selectedCard = -1;
            selectedBuilding = -1;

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
            paused = 0;
            needReset = 0;
        }

        // Menu
        if (mode == 0)
        {
            if (IsKeyPressed(KEY_ONE))
            {
                PlaySound(selectSound);
                mode = 1;
            }
            if (IsKeyPressed(KEY_TWO))
            {
                PlaySound(selectSound);
                mode = 2;
            }

            BeginDrawing();
            ClearBackground(BLACK);
            drawMenu();
            EndDrawing();
            continue;
        }

        // Choix de la map
        if (mapChosen == 0)
        {
            for (int i = 0; i < MAP_COUNT; i++)
            {
                if (IsKeyPressed(KEY_ONE + i))
                {
                    PlaySound(selectSound);
                    loadMap(i);
                    mapChosen = 1;
                }
            }

            BeginDrawing();
            ClearBackground(BLACK);
            drawMapMenu();
            EndDrawing();
            continue;
        }

        int playerLost = baseHp <= 0;
        int playerWon = mode == 2 && versus.enemyBaseHp <= 0;
        int gameOver = playerLost == 1 || playerWon == 1;

        // Pause
        if (gameOver == 0 && IsKeyPressed(KEY_P))
        {
            PlaySound(selectSound);
            if (paused == 0)
            {
                paused = 1;
            }
            else
            {
                paused = 0;
            }
        }
        if (paused == 1 && IsKeyPressed(KEY_ENTER))
        {
            PlaySound(selectSound);
            mode = 0;
            mapChosen = 0;
            needReset = 1;
        }

        // Logique du jeu
        if (gameOver == 0 && paused == 0)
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
            towersAttack(buildings, enemies, MAX_ENEMIES);
            towersAttack(enemyBuildings, allies, MAX_ALLIES);
            unitsFight(allies, MAX_ALLIES, enemies, MAX_ENEMIES);
            unitsHeal(allies, MAX_ALLIES);
            unitsHeal(enemies, MAX_ENEMIES);

            // Ennemis
            for (int i = 0; i < MAX_ENEMIES; i++)
            {
                if (enemies[i].active == 1)
                {
                    moveUnit(&enemies[i], speed);

                    if (enemies[i].hp <= 0)
                    {
                        enemies[i].active = 0;
                        survival.kills = survival.kills + 1;
                    }
                    else if (enemies[i].target == lanes[enemies[i].lane].count)
                    {
                        baseHp = baseHp - baseDamage(enemies[i]);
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

                    if (allies[i].hp <= 0)
                    {
                        allies[i].active = 0;
                    }
                    else if (allies[i].target == -1)
                    {
                        if (mode == 2)
                        {
                            versus.enemyBaseHp = versus.enemyBaseHp - baseDamage(allies[i]);
                        }
                        allies[i].active = 0;
                    }
                }
            }
            int previousCard = selectedCard;
            handleClick(&energy, &selectedCard, &selectedBuilding, buildings);

            if (selectedCard != previousCard && selectedCard != -1)
            {
                PlaySound(selectSound);
            }
        }
        else if (gameOver == 1 && IsKeyPressed(KEY_R))
        {
            PlaySound(selectSound);
            mode = 0;
            mapChosen = 0;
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
        drawMap();
        drawBuildings(buildings, DARKGRAY, BLUE, 0);
        drawBuildings(enemyBuildings, MAROON, RED, 1);
        drawLasers(buildings, enemies, MAX_ENEMIES, GREEN);
        drawLasers(enemyBuildings, allies, MAX_ALLIES, PINK);

        for (int i = 0; i < MAX_ENEMIES; i++)
        {
            if (enemies[i].active == 1)
            {
                drawUnit(enemies[i], i, 1, RED);
                DrawText(TextFormat("%d", (int)enemies[i].hp), enemies[i].x - 10, enemies[i].y - 48, 16, WHITE);
            }
        }

        for (int i = 0; i < MAX_ALLIES; i++)
        {
            if (allies[i].active == 1)
            {
                drawUnit(allies[i], i, 0, unitColor[allies[i].type]);
                DrawText(TextFormat("%d", (int)allies[i].hp), allies[i].x - 10, allies[i].y - 48, 16, unitColor[allies[i].type]);
            }
        }

        drawHud(energy, selectedCard);
        drawBaseBar(COLS * TILE_SIZE - 310, 8, "Base Jedi", baseHp, BASE_HP, BLUE);
        drawUpgradePanel(buildings, selectedBuilding, energy);

        if (mode == 1)
        {
            DrawText(TextFormat("Vague %d", survival.wave), 10, 10, 24, YELLOW);
            if (survival.pauseTimer > 0)
            {
                int remaining = (int)(WAVE_PAUSE - survival.pauseTimer) + 1;
                const char *text = TextFormat("Prochaine vague dans %d", remaining);
                DrawText(text, (COLS * TILE_SIZE - MeasureText(text, 30)) / 2, 160, 30, YELLOW);
            }
            if (playerLost == 1)
            {
                drawGameOver(survival);
            }
        }
        else
        {
            drawBaseBar(10, 8, "Base Sith", versus.enemyBaseHp, ENEMY_BASE_HP, RED);
            if (playerLost == 1 || playerWon == 1)
            {
                drawVersusEnd(playerWon);
            }
        }

        if (paused == 1)
        {
            drawPause();
        }

        EndDrawing();
    }

    unloadMapTextures();
    unloadSprites();
    unloadBuildingTextures();
    UnloadSound(selectSound);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}