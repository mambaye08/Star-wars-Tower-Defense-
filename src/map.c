#include <stddef.h>
#include "raylib.h"
#include "map.h"

MapInfo maps[MAP_COUNT] = {
    {
        "Crash Test", NULL, 1,
        {
            {8, {0, 6, 6, 13, 13, 20, 20, 26}, {1, 1, 7, 7, 1, 1, 7, 7}},
        },
        {
            {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
            {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        },
    },
    {
        "Mustafar", "assets/maps/mustafar.png", 2,
        {
            {4, {1, 3, 23, 25}, {4, 2, 2, 4}},
            {4, {1, 3, 23, 25}, {4, 6, 6, 4}},
        },
        {
            {9, 9, 9, 9, 9, 9, 0, 0, 0, 0, 9, 9, 9, 9, 9, 9, 0, 0, 0, 0, 9, 9, 9, 9, 9, 9, 9},
            {9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9},
            {9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9},
            {9, 9, 9, 9, 9, 0, 0, 0, 0, 9, 9, 0, 0, 0, 0, 0, 9, 9, 0, 0, 0, 0, 9, 9, 9, 9, 9},
            {9, 9, 9, 9, 9, 0, 0, 0, 0, 9, 9, 0, 0, 0, 0, 0, 9, 9, 0, 0, 0, 0, 9, 9, 9, 9, 9},
            {9, 9, 9, 9, 9, 0, 0, 0, 0, 9, 9, 0, 0, 0, 0, 0, 9, 9, 0, 0, 0, 0, 9, 9, 9, 9, 9},
            {9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9},
            {9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9},
            {9, 9, 9, 9, 0, 0, 0, 0, 9, 9, 9, 9, 0, 0, 0, 0, 9, 9, 9, 0, 0, 0, 0, 9, 9, 9, 9},
        },
    },
    {
        "Hangar imperial", "assets/maps/hangar.png", 3,
        {
            {4, {1, 3, 23, 25}, {3, 1, 1, 3}},
            {2, {1, 25}, {3, 3}},
            {4, {1, 4, 22, 25}, {3, 6, 6, 3}},
        },
        {
            {9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9},
            {9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9},
            {9, 9, 9, 9, 0, 0, 0, 0, 0, 0, 0, 0, 9, 9, 9, 0, 0, 0, 0, 0, 0, 0, 0, 9, 9, 9, 9},
            {9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9},
            {9, 9, 9, 9, 0, 0, 0, 0, 0, 0, 0, 0, 9, 9, 9, 0, 0, 0, 0, 0, 0, 0, 0, 9, 9, 9, 9},
            {9, 9, 9, 9, 0, 0, 0, 0, 0, 0, 0, 0, 9, 9, 9, 0, 0, 0, 0, 0, 0, 0, 0, 9, 9, 9, 9},
            {9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9},
            {9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9},
            {9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9},
        },
    },
    {
        "Tatooine", "assets/maps/tatooine.png", 2,
        {
            {7, {1, 4, 10, 13, 16, 22, 25}, {4, 1, 1, 4, 7, 7, 4}},
            {7, {1, 4, 10, 13, 16, 22, 25}, {4, 7, 7, 4, 1, 1, 4}},
        },
        {
            {9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 0, 0, 0, 0, 0, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9},
            {9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9},
            {9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 0, 0, 0, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9},
            {9, 9, 9, 9, 9, 0, 0, 0, 0, 0, 9, 9, 9, 9, 9, 9, 9, 0, 0, 0, 0, 0, 9, 9, 9, 9, 9},
            {9, 9, 9, 9, 9, 0, 0, 0, 0, 0, 9, 9, 9, 9, 9, 9, 9, 0, 0, 0, 0, 0, 9, 9, 9, 9, 9},
            {9, 9, 9, 9, 9, 0, 0, 0, 0, 0, 9, 9, 9, 9, 9, 9, 9, 0, 0, 0, 0, 0, 9, 9, 9, 9, 9},
            {9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 0, 0, 0, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9},
            {9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9},
            {9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 0, 0, 0, 0, 0, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9, 9},
        },
    },
};

int map[ROWS][COLS];
Lane lanes[MAX_LANES];
int laneCount = 0;

Texture2D mapTextures[MAP_COUNT];
int currentMap = 0;
int mapFlipped = 0;

void loadMapTextures(void)
{
    for (int i = 0; i < MAP_COUNT; i++)
    {
        mapTextures[i].id = 0;
        if (maps[i].imagePath != NULL)
        {
            mapTextures[i] = LoadTexture(maps[i].imagePath);
        }
    }
}

void unloadMapTextures(void)
{
    for (int i = 0; i < MAP_COUNT; i++)
    {
        if (mapTextures[i].id != 0)
        {
            UnloadTexture(mapTextures[i]);
        }
    }
}

// Avance d'une case vers la cible, comme le font les unites
void stepToward(int *col, int *row, int targetCol, int targetRow)
{
    if (*col < targetCol)
    {
        *col = *col + 1;
    }
    else if (*col > targetCol)
    {
        *col = *col - 1;
    }

    if (*row < targetRow)
    {
        *row = *row + 1;
    }
    else if (*row > targetRow)
    {
        *row = *row - 1;
    }
}

// flipped = 1 : la map est retournee de gauche a droite (quand le joueur choisit les Sith)
void loadMap(int index, int flipped)
{
    currentMap = index;
    mapFlipped = flipped;

    for (int row = 0; row < ROWS; row++)
    {
        for (int col = 0; col < COLS; col++)
        {
            if (flipped == 1)
            {
                map[row][col] = maps[index].layout[row][COLS - 1 - col];
            }
            else
            {
                map[row][col] = maps[index].layout[row][col];
            }
        }
    }

    laneCount = maps[index].laneCount;
    for (int l = 0; l < laneCount; l++)
    {
        lanes[l] = maps[index].lanes[l];

        // En miroir, on retourne aussi les chemins (et on les parcourt a l'envers pour partir de la gauche)
        if (flipped == 1)
        {
            Lane source = maps[index].lanes[l];
            for (int i = 0; i < source.count; i++)
            {
                lanes[l].col[i] = COLS - 1 - source.col[source.count - 1 - i];
                lanes[l].row[i] = source.row[source.count - 1 - i];
            }
        }

        for (int i = 0; i < lanes[l].count - 1; i++)
        {
            int col = lanes[l].col[i];
            int row = lanes[l].row[i];
            map[row][col] = 1;

            while (col != lanes[l].col[i + 1] || row != lanes[l].row[i + 1])
            {
                stepToward(&col, &row, lanes[l].col[i + 1], lanes[l].row[i + 1]);
                map[row][col] = 1;
            }
        }
    }
}

int nearestLane(int col, int row)
{
    int laneDistance[MAX_LANES];

    for (int l = 0; l < laneCount; l++)
    {
        laneDistance[l] = 100000;

        for (int i = 0; i < lanes[l].count - 1; i++)
        {
            int c = lanes[l].col[i];
            int r = lanes[l].row[i];

            while (1)
            {
                int distance = (c - col) * (c - col) + (r - row) * (r - row);
                if (distance < laneDistance[l])
                {
                    laneDistance[l] = distance;
                }

                if (c == lanes[l].col[i + 1] && r == lanes[l].row[i + 1])
                {
                    break;
                }
                stepToward(&c, &r, lanes[l].col[i + 1], lanes[l].row[i + 1]);
            }
        }
    }

    int best = 0;
    for (int l = 1; l < laneCount; l++)
    {
        if (laneDistance[l] < laneDistance[best])
        {
            best = l;
        }
    }

    // En cas d'egalite, on tire au hasard parmi les chemins les plus proches
    int candidates[MAX_LANES];
    int count = 0;
    for (int l = 0; l < laneCount; l++)
    {
        if (laneDistance[l] == laneDistance[best])
        {
            candidates[count] = l;
            count = count + 1;
        }
    }
    return candidates[GetRandomValue(0, count - 1)];
}

void drawMap(void)
{
    Texture2D background = mapTextures[currentMap];

    if (background.id != 0)
    {
        Rectangle source = {0, 0, background.width, background.height};
        if (mapFlipped == 1)
        {
            source.width = -source.width;
        }
        Rectangle dest = {0, 0, COLS * TILE_SIZE, ROWS * TILE_SIZE};
        DrawTexturePro(background, source, dest, (Vector2){0, 0}, 0, WHITE);
    }

    for (int row = 0; row < ROWS; row++)
    {
        for (int col = 0; col < COLS; col++)
        {
            int x = col * TILE_SIZE;
            int y = row * TILE_SIZE;

            if (background.id == 0 && map[row][col] == 1)
            {
                DrawRectangle(x, y, TILE_SIZE, TILE_SIZE, BROWN);
            }

            if (map[row][col] == 0)
            {
                DrawRectangleLines(x, y, TILE_SIZE, TILE_SIZE, Fade(WHITE, 0.25f));
            }
        }
    }
}

void drawMapPreview(int index, Rectangle dest)
{
    if (mapTextures[index].id != 0)
    {
        Rectangle source = {0, 0, mapTextures[index].width, mapTextures[index].height};
        DrawTexturePro(mapTextures[index], source, dest, (Vector2){0, 0}, 0, WHITE);
        return;
    }

    // Pas d'image : on dessine le chemin en miniature
    DrawRectangleRec(dest, (Color){30, 30, 30, 255});
    float cellW = dest.width / COLS;
    float cellH = dest.height / ROWS;

    for (int l = 0; l < maps[index].laneCount; l++)
    {
        Lane lane = maps[index].lanes[l];
        for (int i = 0; i < lane.count - 1; i++)
        {
            Vector2 start = {dest.x + (lane.col[i] + 0.5f) * cellW, dest.y + (lane.row[i] + 0.5f) * cellH};
            Vector2 end = {dest.x + (lane.col[i + 1] + 0.5f) * cellW, dest.y + (lane.row[i + 1] + 0.5f) * cellH};
            DrawLineEx(start, end, 4, BROWN);
        }
    }
}
