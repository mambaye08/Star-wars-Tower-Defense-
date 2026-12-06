#include "raylib.h"
#include <stddef.h>

typedef struct {
    Rectangle source;
    Vector2 pieds;
} Pose;

typedef struct {
    const char *nom;
    const Pose *poses;
    int nombre;
    float duree;
    bool boucle;
} Animation;

static const Pose REPOS[] = {
    { { 11, 28, 20, 54 }, { 10, 49 } },
    { { 39, 28, 20, 54 }, { 10, 49 } },
    { { 66, 28, 20, 54 }, { 10, 49 } },
};

static const Pose MARCHE[] = {
    { { 3, 206, 32, 52 }, { 15, 46 } },
    { { 39, 206, 33, 52 }, { 16, 46 } },
    { { 76, 206, 31, 52 }, { 15, 46 } },
    { { 115, 206, 17, 52 }, { 9, 46 } },
    { { 139, 206, 22, 52 }, { 11, 46 } },
    { { 165, 206, 24, 52 }, { 12, 46 } },
    { { 194, 206, 23, 52 }, { 11, 46 } },
    { { 225, 206, 23, 52 }, { 11, 46 } },
};


static const Pose SABRE[] = {
    { { 259, 273, 38, 50 }, { 14, 49 } },
    { { 304, 266, 33, 57 }, { 18, 56 } },
    { { 341, 279, 66, 44 }, { 22, 43 } },
    { { 412, 279, 64, 44 }, { 17, 43 } },
    { { 484, 279, 64, 44 }, { 18, 43 } },
    { { 569, 271, 59, 57 }, { 11, 51 } },
    { { 635, 261, 74, 74 }, { 31, 61 } },
    { { 248, 352, 74, 82 }, { 32, 62 } },
    { { 348, 337, 44, 78 }, { 11, 77 } },
    { { 395, 369, 51, 46 }, { 14, 45 } },
    { { 457, 336, 53, 79 }, { 17, 78 } },
    { { 515, 332, 65, 83 }, { 14, 82 } },
    { { 259, 273, 38, 50 }, { 14, 49 } },
};

static const Pose MORT[] = {
    { { 111, 28, 35, 54 }, { 18, 47 } },
    { { 151, 28, 52, 54 }, { 26, 47 } },
};


static const Pose DISPARITION[] = {
    { { 151, 28, 52, 54 }, { 26, 47 } }
};


int main(void)
{
    InitWindow(1000, 700, "Luke Skywalker - Animations");
    SetTargetFPS(60);
    const char *chemin = "assets/luke-skywalker.png";
    if (!FileExists(chemin)) {
        chemin = TextFormat("%sassets/luke-skywalker.png", GetApplicationDirectory());
    }
    Image planche = LoadImage(chemin);
    Texture2D texture = { 0 };
    if (planche.data != NULL) {
        
        ImageFormat(&planche, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
        ImageColorReplace(&planche, MAGENTA, BLANK);
        texture = LoadTextureFromImage(planche);
        UnloadImage(planche);
        if (texture.id != 0) SetTextureFilter(texture, TEXTURE_FILTER_POINT);
    }

    const Animation animations[] = {
        { "IDLE", REPOS, sizeof REPOS / sizeof REPOS[0], 0.15f, true },
        { "MARCHE", MARCHE, sizeof MARCHE / sizeof MARCHE[0], 0.09f, true },
        { "ATTAQUE", SABRE, sizeof SABRE / sizeof SABRE[0], 0.09f, true },
        { "MORT", MORT, sizeof MORT / sizeof MORT[0], 0.25f, false },
        { "DISPARITION", DISPARITION, 1, 1.20f, false }
    };
    int selection = 0;
    int image = 0;
    float temps = 0;
    float echelle = 5;
    bool lecture = true;
    bool terminee = false;
    bool ancrageHaut = false;

    while (!WindowShouldClose()) {
        for (int i = 0; i < 5; i++) {
            if (IsKeyPressed(KEY_ONE + i)) {
                selection = i;
                image = 0;
                temps = 0;
                terminee = false;
            }
        }
        if (IsKeyPressed(KEY_SPACE)) lecture = !lecture;
        if (IsKeyPressed(KEY_TAB)) ancrageHaut = !ancrageHaut;
        echelle += GetMouseWheelMove() * 0.5f;
        if (echelle < 1) echelle = 1;
        if (echelle > 8) echelle = 8;
        const Animation *animation = &animations[selection];
        if (lecture && !terminee) {
            temps += GetFrameTime();
            while (temps >= animation->duree) {
                temps -= animation->duree;
                if (image + 1 < animation->nombre) image++;
                else if (animation->boucle) image = 0;
                else {
                    terminee = true;
                    temps = 0;
                    break;
                }
            }
        }
        if (terminee && selection == 3) {
            selection = 4;
            image = 0;
            temps = 0;
            terminee = false;
        }
        animation = &animations[selection];
        bool visible = selection != 4 || (!terminee && (int)(temps / 0.08f) % 2 == 0);

        BeginDrawing();
        ClearBackground((Color){ 60, 60, 60, 255 });
        const Pose *pose = &animation->poses[image];
        DrawText("Personnage : Luke Skywalker", 10, 10, 20, RAYWHITE);
        DrawText(TextFormat("Animation  : %s  (%s)", animation->nom,
                            animation->boucle ? "boucle" : "une fois"),
                 10, 35, 20, RAYWHITE);
        DrawText("Vue de profil", 10, 60, 20, RAYWHITE);
        DrawText(TextFormat("Frame      : %d / %d", image, animation->nombre - 1),
                 10, 85, 20, RAYWHITE);
        DrawText(TextFormat("Rectangle  : x=%d y=%d w=%d h=%d",
                            (int)pose->source.x, (int)pose->source.y,
                            (int)pose->source.width, (int)pose->source.height),
                 10, 110, 20, YELLOW);
        DrawText(TextFormat("Lecture : %s (espace)   Ancrage : %s (tab)   Zoom : x%.1f (molette)",
                            lecture ? "ON" : "OFF", ancrageHaut ? "tete" : "pieds", echelle),
                 10, 135, 20, RAYWHITE);
        for (int i = 0; i < 5; i++) {
            DrawText(TextFormat("%d  %s", i + 1, animations[i].nom),
                     760, 10 + 25 * i, 20, selection == i ? YELLOW : RAYWHITE);
        }
        DrawLine(300, 560, 700, 560, Fade(YELLOW, 0.5f));
        if (texture.id != 0 && visible) {
            Rectangle destination = {
                500 - pose->pieds.x * echelle,
                ancrageHaut ? 560 : 560 - pose->pieds.y * echelle,
                pose->source.width * echelle,
                pose->source.height * echelle
            };
            DrawTexturePro(texture, pose->source, destination,
                           (Vector2){ 0, 0 }, 0, WHITE);
        } else if (texture.id == 0) {
            DrawText("Image introuvable: assets/luke-skywalker.png", 25, 190, 22, ORANGE);
        }
        EndDrawing();
    }
    if (texture.id != 0) UnloadTexture(texture);
    CloseWindow();
    return 0;
}
