#include "raylib.h"

#define TILE_SIZE 64
#define COLS 12
#define ROWS 9
#define WAYPOINT_COUNT 8

int map[ROWS][COLS] = {
    {0,0,0,0,0,0,0,0,0,0,0,0},
    {1,1,1,1,0,0,0,0,0,0,0,0},
    {0,0,0,1,0,0,0,0,0,0,0,0},
    {0,0,0,1,0,0,1,1,1,1,0,0},
    {0,0,0,1,0,0,1,0,0,1,0,0},
    {0,0,0,1,1,1,1,0,0,1,0,0},
    {0,0,0,0,0,0,0,0,0,1,0,0},
    {0,0,0,0,0,0,0,0,0,1,1,1},
    {0,0,0,0,0,0,0,0,0,0,0,0},
};

int waypointCol[WAYPOINT_COUNT] = {0,3,3,6,6,9,9,11};
int waypointRow[WAYPOINT_COUNT] = {1,1,5,5,3,3,7,7};

int main() {
  InitWindow(COLS * TILE_SIZE, ROWS * TILE_SIZE, "Star Wars Tower Defense");

  float enemyX = waypointCol[0] * TILE_SIZE + TILE_SIZE /2;
  float enemyY = waypointRow[0] * TILE_SIZE + TILE_SIZE / 2;
  int target = 1;
  float speed = 100;

  while (!WindowShouldClose()) {
   if (target < WAYPOINT_COUNT) {
        float targetX = waypointCol[target] * TILE_SIZE + TILE_SIZE / 2;
        float targetY = waypointRow[target] * TILE_SIZE + TILE_SIZE / 2;
        float step = speed * GetFrameTime();
        if (enemyX < targetX) {
            enemyX = enemyX + step; 
            if (enemyX > targetX) {
                enemyX = targetX;
            }
        }

        if (enemyY < targetY) {
            enemyY = enemyY + step;
            if (enemyY > targetY) {
                enemyY = targetY;
            }
        } else if (enemyY > targetY) {
            enemyY = enemyY - step;
            if (enemyY < targetY) {
                enemyY = targetY;
            }
        }

        if (enemyX == targetX && enemyY == targetY) {
            target = target + 1;
        }
   }

    BeginDrawing();
    ClearBackground(BLACK);

    for (int row = 0; row < ROWS; row++) {
        for (int col = 0; col < COLS; col++) {

            int x = col * TILE_SIZE;
            int y = row * TILE_SIZE;

            if (map[row][col] == 1) {
                DrawRectangle(x, y, TILE_SIZE, TILE_SIZE, BROWN);
            }

            DrawRectangleLines(x, y, TILE_SIZE, TILE_SIZE, DARKGRAY);
        }
    }

    for (int i = 0; i < WAYPOINT_COUNT; i++) {
        int wx = waypointCol[i] * TILE_SIZE + TILE_SIZE /2;
        int wy = waypointRow[i] * TILE_SIZE + TILE_SIZE /2;
        DrawCircle(wx, wy, 6, YELLOW);
    }
    DrawCircle(enemyX, enemyY, 20, RED);
    EndDrawing();
  }
  CloseWindow();
  return 0;
}