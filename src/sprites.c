#include <stddef.h>
#include "raylib.h"
#include "config.h"
#include "sprites.h"

SpriteInfo sprites[SPRITE_COUNT] = {
    // han
    {
        "assets/sprites/han-solo.png", 1, 1, 44,
        8,
        {
            {5, 312, 27, 63},
            {35, 312, 34, 63},
            {72, 312, 27, 63},
            {108, 312, 15, 63},
            {128, 312, 23, 63},
            {155, 312, 34, 63},
            {192, 312, 28, 63},
            {227, 312, 17, 63}
        },
        2,
        {
            {186, 110, 40, 64},
            {186, 110, 40, 64}
        },
    },
    // luke
    {
        "assets/sprites/luke-skywalker.png", 1, 1, 42,
        8,
        {
            {3, 206, 32, 52},
            {39, 206, 33, 52},
            {76, 206, 31, 52},
            {115, 206, 17, 52},
            {139, 206, 22, 52},
            {165, 206, 24, 52},
            {194, 206, 23, 52},
            {225, 206, 23, 52}
        },
        13,
        {
            {259, 273, 38, 50},
            {304, 266, 33, 57},
            {341, 279, 66, 44},
            {412, 279, 64, 44},
            {484, 279, 64, 44},
            {569, 271, 59, 57},
            {635, 261, 74, 74},
            {248, 352, 74, 82},
            {348, 337, 44, 78},
            {395, 369, 51, 46},
            {457, 336, 53, 79},
            {515, 332, 65, 83},
            {259, 273, 38, 50}
        },
    },
    // stormtrooper
    {
        "assets/sprites/stormtrooper.png", 0, 0, 46,
        9,
        {
            {566, 63, 28, 49},
            {602, 63, 22, 49},
            {632, 63, 20, 49},
            {660, 63, 24, 50},
            {692, 63, 26, 50},
            {726, 63, 25, 50},
            {759, 63, 22, 50},
            {789, 63, 21, 49},
            {818, 63, 28, 49}
        },
        14,
        {
            {158, 206, 20, 50},
            {219, 208, 30, 48},
            {282, 210, 37, 46},
            {347, 210, 39, 46},
            {403, 211, 58, 45},
            {479, 210, 38, 46},
            {544, 210, 41, 46},
            {611, 210, 38, 46},
            {677, 210, 39, 46},
            {743, 209, 38, 47},
            {811, 209, 35, 47},
            {879, 208, 30, 48},
            {947, 207, 26, 49},
            {1016, 206, 20, 50}
        },
    },
    // vador
    {
        "assets/sprites/vader.png", 0, 0, 50,
        8,
        {
            {671, 61, 42, 49},
            {721, 61, 33, 50},
            {762, 61, 26, 51},
            {796, 61, 32, 49},
            {836, 61, 41, 47},
            {885, 61, 35, 50},
            {928, 61, 26, 52},
            {962, 61, 33, 51}
        },
        13,
        {
            {1308, 271, 28, 53},
            {1344, 271, 36, 51},
            {1388, 271, 23, 49},
            {1419, 271, 61, 49},
            {1488, 271, 48, 48},
            {1544, 271, 44, 48},
            {1596, 271, 41, 47},
            {1645, 271, 70, 46},
            {1723, 271, 41, 51},
            {1772, 271, 45, 51},
            {1825, 271, 36, 50},
            {1869, 271, 34, 49},
            {1911, 271, 27, 51}
        },
    },
    // heavy
    {
        "assets/sprites/heavy.png", 0, 0, 56,
        12,
        {
            {102, 339, 117, 89},
            {229, 339, 117, 88},
            {356, 339, 116, 87},
            {482, 339, 115, 87},
            {607, 339, 116, 87},
            {733, 339, 117, 88},
            {860, 339, 118, 89},
            {988, 339, 117, 89},
            {1115, 339, 115, 88},
            {1240, 339, 115, 88},
            {1365, 339, 115, 88},
            {1490, 339, 117, 89}
        },
        7,
        {
            {1190, 563, 134, 88},
            {1334, 563, 142, 88},
            {1486, 563, 144, 88},
            {1640, 563, 143, 88},
            {8, 672, 137, 88},
            {155, 672, 141, 88},
            {306, 672, 143, 88}
        },
    },
    // droid
    {
        "assets/sprites/droid-recruit.png", 0, 0, 46,
        8,
        {
            {753, 76, 38, 50},
            {802, 76, 34, 50},
            {851, 75, 28, 51},
            {895, 74, 33, 52},
            {940, 76, 37, 50},
            {987, 76, 35, 50},
            {1038, 75, 27, 51},
            {1083, 75, 31, 51}
        },
        8,
        {
            {1147, 141, 35, 51},
            {1217, 141, 36, 51},
            {1286, 141, 39, 51},
            {1355, 141, 41, 51},
            {1416, 141, 61, 51},
            {1499, 142, 35, 50},
            {1566, 142, 42, 50},
            {1639, 141, 37, 51}
        },
    },
    // x-wing
    {
        "assets/sprites/x-wing.png", 0, 0, 38,
        5,
        {
            {8, 167, 84, 62},
            {109, 167, 84, 62},
            {210, 167, 84, 62},
            {311, 167, 84, 62},
            {412, 167, 84, 62}
        },
        5,
        {
            {8, 167, 84, 62},
            {109, 167, 84, 62},
            {210, 167, 84, 62},
            {311, 167, 84, 62},
            {412, 167, 84, 62}
        },
    },
    // droide
    {
        "assets/sprites/droide.png", 2, 1, 30,
        1,
        {
            {0, 32, 32, 30}
        },
        1,
        {
            {0, 32, 32, 30}
        },
    },
    // tie fighter
    {
        "assets/sprites/tie-fighter.png", 3, 0, 38,
        5,
        {
            {73, 241, 84, 66},
            {186, 241, 84, 66},
            {298, 241, 84, 66},
            {411, 241, 84, 66},
            {523, 241, 84, 66}
        },
        5,
        {
            {73, 241, 84, 66},
            {186, 241, 84, 66},
            {298, 241, 84, 66},
            {411, 241, 84, 66},
            {523, 241, 84, 66}
        },
    },
};
// Sprite de chaque carte pour chaque camp : [0] Jedi, [1] Sith (-1 = pas de sprite, on dessine un rond)
int sideSprite[2][CARD_COUNT] = {
    {0, 1, 6, -1, 7},
    {2, 3, 8, -1, 5},
};

Texture2D spriteTextures[SPRITE_COUNT];
float spriteScale[SPRITE_COUNT];

// Le fond du droide est violet avec plusieurs nuances : on rend transparent tout pixel "assez violet"
void removePurpleBackground(Image *image)
{
    ImageFormat(image, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
    Color *pixels = (Color *)image->data;

    for (int p = 0; p < image->width * image->height; p++)
    {
        Color c = pixels[p];
        if (c.r > 95 && c.b > 95 && c.r - c.g > 35 && c.b - c.g > 35 && c.r - c.b < 45 && c.b - c.r < 45)
        {
            pixels[p].a = 0;
        }
    }
}

void loadSprites(void)
{
    for (int i = 0; i < SPRITE_COUNT; i++)
    {
        Image image = LoadImage(sprites[i].path);
        spriteTextures[i].id = 0;

        if (image.data != NULL)
        {
            if (sprites[i].colorKey == 1)
            {
                ImageFormat(&image, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
                ImageColorReplace(&image, MAGENTA, BLANK);
            }
            if (sprites[i].colorKey == 2)
            {
                removePurpleBackground(&image);
            }
            if (sprites[i].colorKey == 3)
            {
                ImageFormat(&image, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
                ImageColorReplace(&image, (Color){46, 46, 46, 255}, BLANK);
            }
            spriteTextures[i] = LoadTextureFromImage(image);
            UnloadImage(image);
        }

        float maxHeight = 1;
        for (int f = 0; f < sprites[i].walkCount; f++)
        {
            if (sprites[i].walk[f].height > maxHeight)
            {
                maxHeight = sprites[i].walk[f].height;
            }
        }
        spriteScale[i] = sprites[i].height / maxHeight;
    }
}

void unloadSprites(void)
{
    for (int i = 0; i < SPRITE_COUNT; i++)
    {
        if (spriteTextures[i].id != 0)
        {
            UnloadTexture(spriteTextures[i]);
        }
    }
}

void drawUnit(Unit u, int index, int side, Color fallback)
{
    int s = sideSprite[side][u.type];

    if (s < 0 || spriteTextures[s].id == 0)
    {
        DrawCircle(u.x, u.y, 12, fallback);
        return;
    }

    SpriteInfo *info = &sprites[s];
    Rectangle *frames = info->walk;
    int count = info->walkCount;
    if (u.fighting == 1)
    {
        frames = info->attack;
        count = info->attackCount;
    }

    int frame = ((int)(GetTime() * 10) + index) % count;
    Rectangle source = frames[frame];
    float scale = spriteScale[s];

    Rectangle dest;
    dest.width = source.width * scale;
    dest.height = source.height * scale;
    dest.x = u.x - dest.width / 2;
    dest.y = u.y + TILE_SIZE / 3 - dest.height;

    // On retourne l'image si le dessin ne regarde pas dans le sens de la marche
    int goesRight = u.dir == 1;
    if (goesRight != info->facesRight)
    {
        source.width = -source.width;
    }

    // Les vaisseaux volent : on les dessine plus haut, avec une ombre au sol
    if (u.type == SHIP_TYPE)
    {
        DrawEllipse(u.x, u.y + TILE_SIZE / 4, dest.width / 3, 5, Fade(BLACK, 0.4f));
        dest.y = dest.y - 16;
    }

    DrawTexturePro(spriteTextures[s], source, dest, (Vector2){0, 0}, 0, WHITE);
}
