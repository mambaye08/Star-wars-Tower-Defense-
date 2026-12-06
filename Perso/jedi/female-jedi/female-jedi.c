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
    { { 5, 7, 39, 46 }, { 14.5f, 46.0f } },
    { { 49, 7, 39, 46 }, { 14.5f, 46.0f } },
    { { 92, 7, 40, 46 }, { 14.5f, 46.0f } },
    { { 137, 7, 41, 46 }, { 14.5f, 46.0f } },
    { { 182, 7, 41, 46 }, { 14.5f, 46.0f } },
};

static const Pose MARCHE[] = {
    { { 10, 359, 42, 53 }, { 28.5f, 53.0f } },
    { { 75, 356, 44, 52 }, { 12.5f, 52.0f } },
    { { 141, 358, 30, 51 }, { 15.5f, 51.0f } },
    { { 198, 359, 26, 53 }, { 18.5f, 53.0f } },
    { { 264, 358, 43, 53 }, { 10.5f, 53.0f } },
    { { 330, 358, 31, 54 }, { 7.5f, 54.0f } },
    { { 385, 359, 31, 53 }, { 8.0f, 53.0f } },
    { { 444, 358, 34, 53 }, { 8.0f, 53.0f } },
    { { 497, 358, 30, 54 }, { 9.0f, 54.0f } },
};

static const Pose SABRE[] = {
    { { 20, 682, 38, 46 }, { 22.5f, 46.0f } },
    { { 77, 684, 64, 44 }, { 18.5f, 44.0f } },
    { { 155, 686, 71, 42 }, { 14.5f, 42.0f } },
    { { 239, 686, 71, 42 }, { 14.5f, 42.0f } },
    { { 318, 686, 70, 42 }, { 14.5f, 42.0f } },
    { { 400, 684, 63, 44 }, { 14.5f, 44.0f } },
    { { 481, 683, 62, 45 }, { 14.5f, 45.0f } },
    { { 555, 682, 55, 46 }, { 14.5f, 46.0f } },
    { { 628, 682, 47, 46 }, { 14.5f, 46.0f } },
};

static const Pose MORT[] = {
    { { 10, 414, 32, 55 }, { 7.0f, 55.0f } },
    { { 57, 422, 49, 44 }, { 35.0f, 44.0f } },
    { { 121, 417, 53, 51 }, { 44.0f, 51.0f } },
    { { 193, 420, 53, 44 }, { 26.5f, 44.0f } },
    { { 272, 424, 49, 41 }, { 24.5f, 41.0f } },
    { { 336, 426, 61, 33 }, { 31.0f, 33.0f } },
    { { 423, 437, 71, 17 }, { 26.0f, 17.0f } },
};

static const Pose DISPARITION[] = {
    { { 423, 437, 71, 17 }, { 26.0f, 17.0f } },
};

int main(void)
{
    InitWindow(1000, 700, "Female Jedi - Animations");
    SetTargetFPS(60);
    const char *chemin = "assets/female-jedi.png";
    if (!FileExists(chemin)) {
        chemin = TextFormat("%sassets/female-jedi.png", GetApplicationDirectory());
    }
    Image planche = LoadImage(chemin);
    Texture2D texture = { 0 };
    if (planche.data != NULL) {
        // Le canal alpha doit exister avant de supprimer le fond bleu.
        ImageFormat(&planche, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
        ImageColorReplace(&planche, (Color){ 0, 162, 232, 255 }, BLANK);
        texture = LoadTextureFromImage(planche);
        UnloadImage(planche);
        if (texture.id != 0) SetTextureFilter(texture, TEXTURE_FILTER_POINT);
    }

    const Animation animations[] = {
        { "IDLE", REPOS, sizeof REPOS / sizeof REPOS[0], 0.15f, true },
        { "MARCHE", MARCHE, sizeof MARCHE / sizeof MARCHE[0], 0.09f, true },
        { "ATTAQUE", SABRE, sizeof SABRE / sizeof SABRE[0], 0.08f, true },
        { "MORT", MORT, sizeof MORT / sizeof MORT[0], 0.12f, false },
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
        DrawText("Personnage : Female Jedi", 10, 10, 20, RAYWHITE);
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
            DrawText("Image introuvable: assets/female-jedi.png", 25, 190, 22, ORANGE);
        }
        EndDrawing();
    }
    if (texture.id != 0) UnloadTexture(texture);
    CloseWindow();
    return 0;
}
