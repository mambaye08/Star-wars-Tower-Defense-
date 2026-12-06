#include "raylib.h"
#include "map.h"
#include "card.h"

char cardNames[CARD_COUNT][CARD_NAME_LEN] = {"Caserne", "Temple", "Hangar", "Tour", "Atelier"};
int cardCost[CARD_COUNT] = {3, 6, 5, 3, 4};

Rectangle buttonA = {480, ROWS * TILE_SIZE + 45, 135, 40};
Rectangle buttonB = {625, ROWS * TILE_SIZE + 45, 135, 40};

void upgradeBuilding(Building *b, int spec, float *energy)
{
    if (b->level >= MAX_LEVEL || *energy < UPGRADE_COST)
    {
        return;
    }
    if (b->spec == 0)
    {
        b->spec = spec;
    }
    if (b->spec != spec)
    {
        return;
    }
    b->level = b->level + 1;
    *energy = *energy - UPGRADE_COST;
}

void handleClick(float *energy, int *selectedCard, int *selectedBuilding, Building buildings[])
{
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) == 0)
    {
        return;
    }

    Vector2 mouse = GetMousePosition();

    // Zone du bas : cartes et panneau d'amelioration
    if (mouse.y >= ROWS * TILE_SIZE)
    {
        for (int i = 0; i < CARD_COUNT; i++)
        {
            Rectangle card = {10 + i * (CARD_W + 10), ROWS * TILE_SIZE + 10, CARD_W, CARD_H};
            if (CheckCollisionPointRec(mouse, card))
            {
                *selectedCard = i;
                *selectedBuilding = -1;
            }
        }

        if (*selectedBuilding >= 0)
        {
            Building *b = &buildings[*selectedBuilding];
            if (CheckCollisionPointRec(mouse, buttonA))
            {
                upgradeBuilding(b, 1, energy);
            }
            if (CheckCollisionPointRec(mouse, buttonB))
            {
                upgradeBuilding(b, 2, energy);
            }
        }
        return;
    }

    // Zone de la carte
    int col = mouse.x / TILE_SIZE;
    int row = mouse.y / TILE_SIZE;
    int card = *selectedCard;

    // Clic sur un de nos batiments : on le selectionne, meme si une carte etait choisie
    if (map[row][col] == 3)
    {
        *selectedBuilding = findBuilding(buildings, col, row);
        *selectedCard = -1;
        return;
    }

    *selectedBuilding = -1;

    if (card == -1)
    {
        return;
    }

    if (col >= COLS / 2 && map[row][col] == 0 && *energy >= cardCost[card])
    {
        if (placeBuilding(buildings, col, row, card) == 1)
        {
            map[row][col] = 3;
            *energy = *energy - cardCost[card];
            *selectedCard = -1;
        }
    }
}

void drawUpgradeButton(Rectangle r, const char *text, int enabled)
{
    Color c = DARKGRAY;
    if (enabled == 1)
    {
        c = DARKGREEN;
    }
    DrawRectangleRec(r, c);
    DrawText(text, r.x + 8, r.y + 10, 20, WHITE);
}

void drawUpgradePanel(Building buildings[], int selectedBuilding, float energy)
{
    if (selectedBuilding < 0)
    {
        return;
    }

    Building b = buildings[selectedBuilding];
    int canPay = energy >= UPGRADE_COST;

    DrawRectangleLines(b.col * TILE_SIZE, b.row * TILE_SIZE, TILE_SIZE, TILE_SIZE, YELLOW);

    const char *title = cardNames[b.type];
    if (b.spec == 0)
    {
        DrawText(TextFormat("%s  niv %d", title, b.level), 480, ROWS * TILE_SIZE + 15, 20, WHITE);
    }
    else
    {
        DrawText(TextFormat("%s %s  niv %d", title, specName(b.type, b.spec), b.level), 480, ROWS * TILE_SIZE + 15, 20, WHITE);
    }

    if (b.level >= MAX_LEVEL)
    {
        DrawText("Niveau max", 480, ROWS * TILE_SIZE + 55, 20, YELLOW);
        return;
    }

    if (b.spec == 0 || b.spec == 1)
    {
        drawUpgradeButton(buttonA, TextFormat("%s (%d)", specName(b.type, 1), UPGRADE_COST), canPay);
    }
    if (b.spec == 0 || b.spec == 2)
    {
        drawUpgradeButton(buttonB, TextFormat("%s (%d)", specName(b.type, 2), UPGRADE_COST), canPay);
    }
}
