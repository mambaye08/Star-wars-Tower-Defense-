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
    { { 139, 28, 17, 60 }, { 8, 57 } },
};

static const Pose MARCHE[] = {
    { { 5, 312, 27, 63 }, { 13, 55 } },
    { { 35, 312, 34, 63 }, { 16, 55 } },
    { { 72, 312, 27, 63 }, { 13, 55 } },
    { { 108, 312, 15, 63 }, { 7, 55 } },
    { { 128, 312, 23, 63 }, { 11, 55 } },
    { { 155, 312, 34, 63 }, { 16, 55 } },
    { { 192, 312, 28, 63 }, { 14, 55 } },
    { { 227, 312, 17, 63 }, { 8, 55 } },
};

static const Pose TIR[] = {
    { { 186, 110, 40, 64 }, { 12, 59 } },
    { { 186, 110, 40, 64 }, { 13, 59 } },
};

static const Pose MORT[] = {
    { { 237, 27, 53, 63 }, { 26, 43 } },
};

static const Pose DISPARITION[] = {
    { { 237, 27, 53, 63 }, { 26, 43 } },
};

int main(void)
{
    InitWindow(1000, 700, "Han Solo - Animations");
    SetTargetFPS(60);
    const char *chemin = "assets/han-solo.png";
    if (!FileExists(chemin)) {
        chemin = TextFormat("%sassets/han-solo.png", GetApplicationDirectory());
    }
    Image planche = LoadImage(chemin);
    Texture2D texture = { 0 };
    if (planche.data != NULL) {
        // Le canal alpha doit exister avant de supprimer le fond rose.
        ImageFormat(&planche, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
        ImageColorReplace(&planche, MAGENTA, BLANK);
        texture = LoadTextureFromImage(planche);
        UnloadImage(planche);
        if (texture.id != 0) SetTextureFilter(texture, TEXTURE_FILTER_POINT);
    }

    const Animation animations[] = {
        { "IDLE", REPOS, sizeof REPOS / sizeof REPOS[0], 0.15f, true },
        { "MARCHE", MARCHE, sizeof MARCHE / sizeof MARCHE[0], 0.09f, true },
        { "ATTAQUE", TIR, sizeof TIR / sizeof TIR[0], 0.12f, true },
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
        DrawText("Personnage : Han Solo", 10, 10, 20, RAYWHITE);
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
            if (selection == 2 && image == 1) {
                float avance = temps / animation->duree * 8.0f;
                Rectangle projectile = { 368, 33, 46, 12 };
                Rectangle cible = {
                    500 + (28.0f + avance) * echelle,
                    destination.y + 12.0f * echelle,
                    23.0f * echelle, 6.0f * echelle
                };
                DrawTexturePro(texture, projectile, cible, (Vector2){ 0, 0 }, 0, WHITE);
            }
        } else if (texture.id == 0) {
            DrawText("Image introuvable: assets/han-solo.png", 25, 190, 22, ORANGE);
        }
        EndDrawing();
    }
    if (texture.id != 0) UnloadTexture(texture);
    CloseWindow();
    return 0;
}
