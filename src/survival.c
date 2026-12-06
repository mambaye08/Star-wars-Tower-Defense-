#include "raylib.h"
#include "config.h"
#include "survival.h"

void updateSurvival(Unit enemies[], Survival *s)
{
    s->spawnTimer = s->spawnTimer + GetFrameTime();
    if (s->spawnTimer >= SPAWN_DELAY && s->toSpawn > 0)
    {
        for (int i = 0; i < MAX_ENEMIES; i++)
        {
            if (enemies[i].active == 0)
            {
                resetEnemy(&enemies[i]);
                enemies[i].hp = 100 + (s->wave - 1) * 30;
                s->toSpawn = s->toSpawn - 1;
                break;
            }
        }
        s->spawnTimer = 0;
    }

    if (s->toSpawn == 0)
    {
        int alive = 0;

        for (int i = 0; i < MAX_ENEMIES; i++)
        {
            if (enemies[i].active == 1)
            {
                alive = alive + 1;
            }
        }

        if (alive == 0)
        {
            s->pauseTimer = s->pauseTimer + GetFrameTime();

            if (s->pauseTimer >= WAVE_PAUSE)
            {
                s->wave = s->wave + 1;
                s->toSpawn = 3 + (s->wave - 1) * 2;
                s->pauseTimer = 0;
            }
        }

       
    }
}

void drawGameOver(Survival s) {
    DrawRectangle(0, 0, COLS * TILE_SIZE, ROWS * TILE_SIZE, Fade(BLACK, 0.7f));
    DrawText("GAME OVER", (COLS * TILE_SIZE - MeasureText("GAME OVER", 60)) / 2, 60, 60, RED);
    const char *waveText = TextFormat("Vague atteinte : %d", s.wave);
    DrawText(waveText, (COLS * TILE_SIZE - MeasureText(waveText, 30)) / 2, 150, 30, WHITE);
    const char *killText = TextFormat("Ennemis detruits : %d", s.kills);
    DrawText(killText, (COLS * TILE_SIZE - MeasureText(killText, 30)) / 2, 195, 30, WHITE);
    DrawText("Appuie sur R pour revenir au menu", (COLS * TILE_SIZE - MeasureText("Appuie sur R pour revenir au menu", 20)) / 2, 270, 20, WHITE);

}