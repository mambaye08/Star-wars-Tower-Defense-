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
    DrawText("GAME OVER", 220, 150, 60, RED);
    DrawText(TextFormat("Vague atteinte : %d", s.wave), 240, 250, 30, WHITE);
    DrawText(TextFormat("Ennemis detruits : %d", s.kills), 220, 300, 30, WHITE);
    DrawText(TextFormat("Appuie sur R pour rejouer"), 250, 400, 20, WHITE);

}