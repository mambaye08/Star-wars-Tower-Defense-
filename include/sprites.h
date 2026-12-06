#ifndef SPRITES_H
#define SPRITES_H

#include "raylib.h"
#include "unit.h"

#define MAX_SPRITE_FRAMES 16
#define SPRITE_COUNT 8

typedef struct
{
    const char *path;
    int colorKey;
    int facesRight;
    int height;
    int walkCount;
    Rectangle walk[MAX_SPRITE_FRAMES];
    int attackCount;
    Rectangle attack[MAX_SPRITE_FRAMES];
} SpriteInfo;

void loadSprites(void);
void unloadSprites(void);
void drawUnit(Unit u, int index, int enemy, Color fallback);

#endif
