#include "map.h"
#include "raylib.h"
#include "card.h"

const char *cardNames[CARD_COUNT] = {"Soldat", "Jedi", "Vaisseau", "Tour", "Droide"};
int cardCost[CARD_COUNT] = {2, 5, 6, 3, 4};

void handleClick(float *energy, int *selectedCard)
{
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        if (GetMouseY() >= ROWS * TILE_SIZE)
        {
            for (int i = 0; i < CARD_COUNT; i++)
            {
                int cardX = 10 + i * (CARD_W + 10);
                int cardY = ROWS * TILE_SIZE + 10;

                if (GetMouseX() >= cardX && GetMouseX() <= cardX + CARD_W && GetMouseY() >= cardY && GetMouseY() <= cardY + CARD_H)
                {
                    *selectedCard = i;
                }
            }
        }
        else
        {
            int col = GetMouseX() / TILE_SIZE;
            int row = GetMouseY() / TILE_SIZE;

            if (*selectedCard == 3)
            {
                if (map[row][col] == 0 && *energy >= cardCost[3])
                {
                    map[row][col] = 2;
                    *energy = *energy - cardCost[3];
                    *selectedCard = -1;
                }
            }
        }
    }
}