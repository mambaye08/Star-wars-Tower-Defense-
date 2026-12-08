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

Texture2D sideLogos[2];
Texture2D menuBackground;
Music musics[4];
int currentMusic = -1;

void loadLogos(void)
{
    sideLogos[SIDE_JEDI] = LoadTexture("assets/logos/jedi.png");
    sideLogos[SIDE_SITH] = LoadTexture("assets/logos/sith.png");
    SetTextureFilter(sideLogos[SIDE_JEDI], TEXTURE_FILTER_BILINEAR);
    SetTextureFilter(sideLogos[SIDE_SITH], TEXTURE_FILTER_BILINEAR);
}

void drawMenuBackground(void)
{
    Rectangle source = {0, 0, menuBackground.width, menuBackground.height};
    Rectangle dest = {0, 0, COLS * TILE_SIZE, ROWS * TILE_SIZE + HUD_HEIGHT};
    DrawTexturePro(menuBackground, source, dest, (Vector2){0, 0}, 0, WHITE);
    DrawRectangle(0, 0, COLS * TILE_SIZE, ROWS * TILE_SIZE + HUD_HEIGHT, Fade(BLACK, 0.45f));
}

void unloadLogos(void)
{
    UnloadTexture(sideLogos[SIDE_JEDI]);
    UnloadTexture(sideLogos[SIDE_SITH]);
}

void drawLogo(int side, float x, float y, float size)
{
    Texture2D logo = sideLogos[side];
    Rectangle source = {0, 0, logo.width, logo.height};
    Rectangle dest = {x, y, size, size};
    DrawTexturePro(logo, source, dest, (Vector2){0, 0}, 0, WHITE);
}

void drawBaseBar(int x, int y, int side, const char *name, int hp, int maxHp, Color color)
{
    drawLogo(side, x, y - 4, 30);
    x = x + 36;

    int width = 264;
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

Rectangle menuButton(int i)
{
    return (Rectangle){(COLS * TILE_SIZE - 360) / 2, 230 + i * 70, 360, 54};
}

Rectangle mapThumbnail(int i)
{
    return (Rectangle){72 + i * (270 + 24), 160, 270, 90};
}

Rectangle backButton(void)
{
    return (Rectangle){(COLS * TILE_SIZE - 200) / 2, 340, 200, 46};
}

int isClicked(Rectangle r)
{
    return IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), r);
}

void drawButton(Rectangle r, const char *text)
{
    Color color = DARKGRAY;
    if (CheckCollisionPointRec(GetMousePosition(), r))
    {
        color = GRAY;
    }

    DrawRectangleRec(r, color);
    DrawRectangleLinesEx(r, 2, YELLOW);
    DrawText(text, r.x + (r.width - MeasureText(text, 26)) / 2, r.y + (r.height - 26) / 2, 26, WHITE);
}

void drawMenu(void)
{
    drawCentered("STAR WARS", 50, 80, YELLOW);
    drawCentered("Tower Defense", 140, 30, WHITE);

    drawButton(menuButton(0), "Mode survie");
    drawButton(menuButton(1), "Mode affrontement");
    drawButton(menuButton(2), "Quitter");
}

void drawSideMenu(void)
{
    drawCentered("CHOISIS TON CAMP", 100, 40, YELLOW);
    drawButton(menuButton(0), "Rebelles");
    drawButton(menuButton(1), "Empire");
    drawLogo(SIDE_JEDI, menuButton(0).x + 10, menuButton(0).y + 5, 44);
    drawLogo(SIDE_SITH, menuButton(1).x + 10, menuButton(1).y + 5, 44);
    drawButton(menuButton(2), "Retour");
}

void drawMapMenu(void)
{
    drawCentered("CHOISIS LA MAP", 70, 40, YELLOW);

    for (int i = 0; i < MAP_COUNT; i++)
    {
        Rectangle r = mapThumbnail(i);
        drawMapPreview(i, r);

        Color border = DARKGRAY;
        if (CheckCollisionPointRec(GetMousePosition(), r))
        {
            border = YELLOW;
        }
        DrawRectangleLinesEx(r, 3, border);

        const char *name = TextFormat("%d : %s", i + 1, maps[i].name);
        DrawText(name, r.x + (r.width - MeasureText(name, 22)) / 2, r.y + r.height + 10, 22, WHITE);
    }

    drawButton(backButton(), "Retour");
}

void drawPause(void)
{
    DrawRectangle(0, 0, COLS * TILE_SIZE, ROWS * TILE_SIZE + HUD_HEIGHT, Fade(BLACK, 0.7f));
    drawCentered("PAUSE", 110, 60, YELLOW);
    drawCentered("P : reprendre", 220, 30, WHITE);
    drawCentered("Entree : retour au menu", 270, 30, WHITE);
}


// Musique : 0 menu, 1 bataille, 2 victoire,  defaites
void changeMusic(int index)
{
    if (index == currentMusic)
    {
        return;
    }
    if (currentMusic >= 0)
    {
        StopMusicStream(musics[currentMusic]);
    }
    PlayMusicStream(musics[index]);
    currentMusic = index;
}

int main()
{
    InitWindow(COLS * TILE_SIZE, ROWS * TILE_SIZE + HUD_HEIGHT, "Star Wars Tower Defense");
    InitAudioDevice();
    Sound selectSound = LoadSound("assets/sons/select_court.wav");
    musics[0] = LoadMusicStream("assets/sons/menu.mp3");
    musics[1] = LoadMusicStream("assets/sons/bataille.ogg");
    musics[2] = LoadMusicStream("assets/sons/victoire.mp3");
    musics[3] = LoadMusicStream("assets/sons/defaite.mp3");
    musics[3].looping = false;
    musics[2].looping = false;
    for (int i = 0; i < 4; i++)
    {
        SetMusicVolume(musics[i], 0.4f);
    }

    SetTargetFPS(60);
    loadMapTextures();
    loadSprites();
    loadBuildingTextures();
    loadLogos();
    menuBackground = LoadTexture("assets/menu/fond.png");
    loadStats("data/cartes.txt");

    int mode = 0;
    int sideChosen = 0;
    int playerSide = SIDE_JEDI;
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
    int quit = 0;

    while (!WindowShouldClose() && quit == 0)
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

        // Musique
        if (mode == 0 || mapChosen == 0)
        {
            changeMusic(0);
        }
        else if (baseHp <= 0)
        {
            changeMusic(3);
        }
        else if (mode == 2 && versus.enemyBaseHp <= 0)
        {
            changeMusic(2);
        }
        else
        {
            changeMusic(1);
        }
        UpdateMusicStream(musics[currentMusic]);

        // Menu
        if (mode == 0)
        {
            if (IsKeyPressed(KEY_ONE) || isClicked(menuButton(0)))
            {
                PlaySound(selectSound);
                mode = 1;
            }
            if (IsKeyPressed(KEY_TWO) || isClicked(menuButton(1)))
            {
                PlaySound(selectSound);
                mode = 2;
            }
            if (isClicked(menuButton(2)))
            {
                quit = 1;
            }

            BeginDrawing();
            ClearBackground(BLACK);
            drawMenuBackground();
            drawMenu();
            EndDrawing();
            continue;
        }

        // Choix du camp
        if (sideChosen == 0)
        {
            if (IsKeyPressed(KEY_ONE) || isClicked(menuButton(0)))
            {
                PlaySound(selectSound);
                playerSide = SIDE_JEDI;
                sideChosen = 1;
            }
            if (IsKeyPressed(KEY_TWO) || isClicked(menuButton(1)))
            {
                PlaySound(selectSound);
                playerSide = SIDE_SITH;
                sideChosen = 1;
            }
            if (isClicked(menuButton(2)))
            {
                PlaySound(selectSound);
                mode = 0;
            }

            BeginDrawing();
            ClearBackground(BLACK);
            drawMenuBackground();
            drawSideMenu();
            EndDrawing();
            continue;
        }

        // Choix de la map
        if (mapChosen == 0)
        {
            for (int i = 0; i < MAP_COUNT; i++)
            {
                if (IsKeyPressed(KEY_ONE + i) || isClicked(mapThumbnail(i)))
                {
                    PlaySound(selectSound);
                    loadMap(i, playerSide == SIDE_SITH);
                    mapChosen = 1;
                }
            }
            if (isClicked(backButton()))
            {
                PlaySound(selectSound);
                sideChosen = 0;
            }

            BeginDrawing();
            ClearBackground(BLACK);
            drawMenuBackground();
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
            sideChosen = 0;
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
            sideChosen = 0;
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
        int enemySide = 1 - playerSide;
        Color playerColor = BLUE;
        Color enemyColor = RED;
        const char *playerBaseName = "Base rebelle";
        const char *enemyBaseName = "Base imperiale";
        if (playerSide == SIDE_SITH)
        {
            playerColor = RED;
            enemyColor = BLUE;
            playerBaseName = "Base imperiale";
            enemyBaseName = "Base rebelle";
        }

        drawBuildings(buildings, DARKGRAY, playerColor, playerSide);
        drawBuildings(enemyBuildings, MAROON, enemyColor, enemySide);
        drawLasers(buildings, enemies, MAX_ENEMIES, GREEN);
        drawLasers(enemyBuildings, allies, MAX_ALLIES, PINK);

        for (int i = 0; i < MAX_ENEMIES; i++)
        {
            if (enemies[i].active == 1)
            {
                drawUnit(enemies[i], i, enemySide, RED);
                DrawText(TextFormat("%d", (int)enemies[i].hp), enemies[i].x - 10, enemies[i].y - 48, 16, WHITE);
            }
        }

        for (int i = 0; i < MAX_ALLIES; i++)
        {
            if (allies[i].active == 1)
            {
                drawUnit(allies[i], i, playerSide, unitColor[allies[i].type]);
                DrawText(TextFormat("%d", (int)allies[i].hp), allies[i].x - 10, allies[i].y - 48, 16, unitColor[allies[i].type]);
            }
        }

        drawHud(energy, selectedCard);
        drawBaseBar(COLS * TILE_SIZE - 310, 8, playerSide, playerBaseName, baseHp, BASE_HP, playerColor);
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
            drawBaseBar(10, 8, enemySide, enemyBaseName, versus.enemyBaseHp, ENEMY_BASE_HP, enemyColor);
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
    unloadLogos();
    UnloadTexture(menuBackground);
    UnloadSound(selectSound);
    for (int i = 0; i < 4; i++)
    {
        UnloadMusicStream(musics[i]);
    }
    CloseAudioDevice();
    CloseWindow();
    return 0;
}