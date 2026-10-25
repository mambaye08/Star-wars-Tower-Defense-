#include "raylib.h"

#define TILE_SIZE 64
#define COLS 12
#define ROWS 9
#define WAYPOINT_COUNT 8

int map[ROWS][COLS] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 1, 0, 0, 1, 1, 1, 1, 0, 0},
    {0, 0, 0, 1, 0, 0, 1, 0, 0, 1, 0, 0},
    {0, 0, 0, 1, 1, 1, 1, 0, 0, 1, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
};

int waypointCol[WAYPOINT_COUNT] = {0, 3, 3, 6, 6, 9, 9, 11};
int waypointRow[WAYPOINT_COUNT] = {1, 1, 5, 5, 3, 3, 7, 7};

int main()
{
    InitWindow(COLS * TILE_SIZE, ROWS * TILE_SIZE, "Star Wars Tower Defense");

    float enemyX = waypointCol[0] * TILE_SIZE + TILE_SIZE / 2;
    float enemyY = waypointRow[0] * TILE_SIZE + TILE_SIZE / 2;
    int target = 1;
    float speed = 100;
    int baseHp = 2;
    float range = 150;
    float enemyHp = 100;
    float damage = 30;

    while (!WindowShouldClose())
    {
        if (baseHp > 0)
        {
            if (target < WAYPOINT_COUNT)
            {
                float targetX = waypointCol[target] * TILE_SIZE + TILE_SIZE / 2;
                float targetY = waypointRow[target] * TILE_SIZE + TILE_SIZE / 2;
                float step = speed * GetFrameTime();
                if (enemyX < targetX)
                {
                    enemyX = enemyX + step;
                    if (enemyX > targetX)
                    {
                        enemyX = targetX;
                    }
                }

                if (enemyY < targetY)
                {
                    enemyY = enemyY + step;
                    if (enemyY > targetY)
                    {
                        enemyY = targetY;
                    }
                }
                else if (enemyY > targetY)
                {
                    enemyY = enemyY - step;
                    if (enemyY < targetY)
                    {
                        enemyY = targetY;
                    }
                }

                if (enemyX == targetX && enemyY == targetY)
                {
                    target = target + 1;
                }
            }
            for (int row = 0; row < ROWS; row++)
            {
                for (int col = 0; col < COLS; col++)
                {
                    if (map[row][col] == 2)
                    {
                        float towerX = col * TILE_SIZE + TILE_SIZE / 2;
                        float towerY = row * TILE_SIZE + TILE_SIZE / 2;
                        float dx = enemyX - towerX;
                        float dy = enemyY - towerY;

                        if (dx * dx + dy * dy < range * range)
                        {
                            enemyHp = enemyHp - damage * GetFrameTime();
                        }
                    }
                }
            }

            if (enemyHp <= 0)
            {
                enemyHp = 100;
                enemyX = waypointCol[0] * TILE_SIZE + TILE_SIZE / 2;
                enemyY = waypointRow[0] * TILE_SIZE + TILE_SIZE / 2;
                target = 1;
            }

           
            if (target == WAYPOINT_COUNT)
            {
                baseHp = baseHp - 1;
                enemyHp = 100;
                enemyX = waypointCol[0] * TILE_SIZE + TILE_SIZE / 2;
                enemyY = waypointRow[0] * TILE_SIZE + TILE_SIZE / 2;
                target = 1;
            }
        }
        if (baseHp <= 0 && IsKeyPressed(KEY_R))
        {   
            enemyHp = 100;
            baseHp = 10;
            enemyX = waypointCol[0] * TILE_SIZE + TILE_SIZE / 2;
            enemyY = waypointRow[0] * TILE_SIZE + TILE_SIZE / 2;
            target = 1;
        }

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            int col = GetMouseX() / TILE_SIZE;
            int row = GetMouseY() / TILE_SIZE;

            if (map[row][col] == 0)
            {
                map[row][col] = 2;
            }
        }
        BeginDrawing();
        ClearBackground(BLACK);

        for (int row = 0; row < ROWS; row++)
        {
            for (int col = 0; col < COLS; col++)
            {

                int x = col * TILE_SIZE;
                int y = row * TILE_SIZE;

                if (map[row][col] == 1)
                {
                    DrawRectangle(x, y, TILE_SIZE, TILE_SIZE, BROWN);
                }

                if (map[row][col] == 2)
                {
                    DrawRectangle(x + 12, y + 12, TILE_SIZE - 24, TILE_SIZE - 24, BLUE);
                    float towerX = x + TILE_SIZE / 2;
                    float towerY = y + TILE_SIZE / 2;

                    float dx = enemyX - towerX;
                    float dy = enemyY - towerY;

                    if (dx * dx + dy * dy < range * range)
                    {
                        DrawLine(towerX, towerY, enemyX, enemyY, GREEN);
                        DrawCircleLines(towerX, towerY, range, DARKGREEN);
                    }
                }

                DrawRectangleLines(x, y, TILE_SIZE, TILE_SIZE, DARKGRAY);
            }
        }

        for (int i = 0; i < WAYPOINT_COUNT; i++)
        {
            int wx = waypointCol[i] * TILE_SIZE + TILE_SIZE / 2;
            int wy = waypointRow[i] * TILE_SIZE + TILE_SIZE / 2;
            DrawCircle(wx, wy, 6, YELLOW);
        }
        DrawCircle(enemyX, enemyY, 20, RED);
        DrawText(TextFormat("%d", (int)enemyHp), enemyX - 10, enemyY - 40, 20, WHITE);
        DrawText(TextFormat("PV base : %d", baseHp), 10, 10, 20, WHITE);
        if (baseHp <= 0)
        {
            DrawText("GAME OVER", 250, 260, 50, RED);
        }
        EndDrawing();
    }
    CloseWindow();
    return 0;
}