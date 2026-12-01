#include "raylib.h"
#include "map.h"
#include "card.h"

const char *cardNames[CARD_COUNT] = {"Caserne", "Temple", "Hangar", "Tour", "Atelier"};
int cardCost[CARD_COUNT] = {3, 6, 5, 3, 4};

void handleClick(float *energy, int *selectedCard, Building buildings[])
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
            int card = *selectedCard;

           
            if (card >= 0 && col >= COLS / 2 && map[row][col] == 0 && *energy >= cardCost[card])
            {
                if (card == 3)
                {
                    map[row][col] = 2;
                }
                else
                {
                    if (placeBuilding(buildings, col, row, card) == 0)
                    {
                        return;
                    }
                    map[row][col] = 3;
                }

                *energy = *energy - cardCost[card];
                *selectedCard = -1;
            }
        }
    }
}