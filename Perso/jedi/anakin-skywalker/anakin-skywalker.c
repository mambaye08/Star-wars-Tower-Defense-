#include "raylib.h"
#include <stddef.h>
#include <stdlib.h>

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
    { { 21, 97, 34, 64 }, { 16, 60 } },
    { { 56, 97, 33, 64 }, { 16, 60 } },
    { { 89, 97, 36, 64 }, { 17, 60 } },
};

static const Pose MARCHE[] = {
    { { 14, 162, 36, 61 }, { 17, 57 } },
    { { 51, 162, 35, 61 }, { 17, 57 } },
    { { 87, 162, 38, 61 }, { 18, 57 } },
    { { 126, 162, 38, 61 }, { 18, 57 } },
    { { 165, 162, 38, 61 }, { 18, 57 } },
};


static const Pose SABRE[] = {
    { { 14, 449, 39, 60 }, { 21, 60 } },
    { { 61, 462, 57, 47 }, { 18, 47 } },
    { { 122, 449, 29, 58 }, { 12, 58 } },
    { { 161, 457, 54, 48 }, { 23, 47 } },
    { { 220, 456, 62, 48 }, { 22, 48 } },
    { { 5, 584, 77, 43 }, { 44, 43 } },
    { { 76, 587, 76, 42 }, { 29, 42 } },
    { { 148, 586, 68, 43 }, { 21, 43 } },
    { { 27, 642, 26, 67 }, { 14, 67 } },
    { { 57, 647, 27, 61 }, { 14, 61 } },
    { { 86, 636, 66, 72 }, { 21, 72 } },
    { { 156, 640, 74, 71 }, { 29, 71 } },
    { { 14, 449, 39, 60 }, { 21, 60 } },
};

static const float DUREES_SABRE[] = {
    0.14f, 0.07f, 0.10f, 0.06f, 0.10f,
    0.09f, 0.07f, 0.12f, 0.11f, 0.09f, 0.07f, 0.12f, 0.22f
};

static const Pose GARDE[] = {
    { { 21, 390, 34, 52 }, { 17, 50 } },
    { { 62, 390, 32, 52 }, { 17, 50 } },
    { { 105, 390, 27, 52 }, { 13, 50 } },
};

static const Pose FORCE[] = {
    { { 18, 1061, 44, 68 }, { 22, 64 } },
    { { 63, 1061, 46, 68 }, { 22, 64 } },
    { { 110, 1061, 47, 68 }, { 22, 64 } },
};

static const Pose MORT[] = {
    { { 13, 1140, 36, 45 }, { 18, 42 } },
    { { 49, 1140, 52, 45 }, { 26, 42 } },
    { { 104, 1140, 56, 45 }, { 28, 42 } },
};

static const Pose DISPARITION[] = {
    { { 104, 1140, 56, 45 }, { 28, 42 } },
};


static Texture2D ExtraireAttaque(Image planche, Pose pose, bool garderArc)
{
    Image extrait = ImageFromImage(planche, pose.source);
    Texture2D resultat = { 0 };
    if (extrait.data == NULL) return resultat;
    int largeur = extrait.width;
    int taille = largeur * extrait.height;
    Color *pixels = extrait.data;
    int *groupes = calloc((size_t)taille, sizeof(int));
    int *file = malloc((size_t)taille * sizeof(int));
    int *surfaces = calloc((size_t)taille + 1, sizeof(int));
    if (!groupes || !file || !surfaces) {
        free(groupes);
        free(file);
        free(surfaces);
        UnloadImage(extrait);
        return resultat;
    }
    int nombre = 0;
    for (int i = 0; i < taille; i++) {
        if (pixels[i].a == 0 || groupes[i] != 0) continue;
        nombre++;
        int debut = 0;
        int fin = 1;
        file[0] = i;
        groupes[i] = nombre;
        while (debut < fin) {
            int courant = file[debut++];
            surfaces[nombre]++;
            int x = courant % largeur;
            int y = courant / largeur;
            const int dx[] = { -1, 1, 0, 0 };
            const int dy[] = { 0, 0, -1, 1 };
            for (int d = 0; d < 4; d++) {
                int nx = x + dx[d];
                int ny = y + dy[d];
                if (nx < 0 || nx >= largeur || ny < 0 || ny >= extrait.height) continue;
                int voisin = ny * largeur + nx;
                if (pixels[voisin].a == 0 || groupes[voisin] != 0) continue;
                groupes[voisin] = nombre;
                file[fin++] = voisin;
            }
        }
    }
    int premier = 0;
    int second = 0;
    for (int i = 1; i <= nombre; i++) {
        if (surfaces[i] > surfaces[premier]) {
            second = premier;
            premier = i;
        } else if (surfaces[i] > surfaces[second]) {
            second = i;
        }
    }
    for (int i = 0; i < taille; i++) {
        if (groupes[i] != premier && (!garderArc || groupes[i] != second)) {
            pixels[i].a = 0;
        }
    }
    resultat = LoadTextureFromImage(extrait);
    if (resultat.id != 0) SetTextureFilter(resultat, TEXTURE_FILTER_POINT);
    free(groupes);
    free(file);
    free(surfaces);
    UnloadImage(extrait);
    return resultat;
}

int main(void)
{
    InitWindow(1000, 700, "Anakin Skywalker - Animations");
    SetTargetFPS(60);
    const char *chemin = "assets/anakin-skywalker.png";
    if (!FileExists(chemin)) {
        chemin = TextFormat("%sassets/anakin-skywalker.png", GetApplicationDirectory());
    }
    Image planche = LoadImage(chemin);
    Texture2D texture = { 0 };
    Texture2D texturesSabre[sizeof SABRE / sizeof SABRE[0]] = { 0 };
    if (planche.data != NULL) {
        // Le canal alpha doit exister avant de supprimer le fond blanc.
        ImageFormat(&planche, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
        ImageColorReplace(&planche, WHITE, BLANK);
        // Petit pixel de la pose voisine, au-dessus de la garde.
        ImageDrawRectangle(&planche, 14, 449, 6, 8, BLANK);
        for (int i = 0; i < (int)(sizeof SABRE / sizeof SABRE[0]); i++) {
            bool garderArc = i == 4 || i == 7 || i == 11;
            texturesSabre[i] = ExtraireAttaque(planche, SABRE[i], garderArc);
        }
        texture = LoadTextureFromImage(planche);
        UnloadImage(planche);
        if (texture.id != 0) SetTextureFilter(texture, TEXTURE_FILTER_POINT);
    }

    const Animation animations[] = {
        { "IDLE", REPOS, sizeof REPOS / sizeof REPOS[0], 0.15f, true },
        { "MARCHE", MARCHE, sizeof MARCHE / sizeof MARCHE[0], 0.09f, true },
        { "ATTAQUE", SABRE, sizeof SABRE / sizeof SABRE[0], 0.09f, true },
        { "GARDE", GARDE, sizeof GARDE / sizeof GARDE[0], 0.14f, true },
        { "FORCE", FORCE, sizeof FORCE / sizeof FORCE[0], 0.14f, true },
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
        for (int i = 0; i < 7; i++) {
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
            float dureePose = selection == 2 ? DUREES_SABRE[image] : animation->duree;
            while (temps >= dureePose) {
                temps -= dureePose;
                if (image + 1 < animation->nombre) image++;
                else if (animation->boucle) image = 0;
                else {
                    terminee = true;
                    temps = 0;
                    break;
                }
                dureePose = selection == 2 ? DUREES_SABRE[image] : animation->duree;
            }
        }
        if (terminee && selection == 5) {
            selection = 6;
            image = 0;
            temps = 0;
            terminee = false;
        }
        animation = &animations[selection];
        bool visible = selection != 6 || (!terminee && (int)(temps / 0.08f) % 2 == 0);

        BeginDrawing();
        ClearBackground((Color){ 60, 60, 60, 255 });
        const Pose *pose = &animation->poses[image];
        DrawText("Personnage : Anakin Skywalker", 10, 10, 20, RAYWHITE);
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
        for (int i = 0; i < 7; i++) {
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
            Texture2D imagePose = texture;
            Rectangle sourcePose = pose->source;
            if (selection == 2 && texturesSabre[image].id != 0) {
                imagePose = texturesSabre[image];
                sourcePose = (Rectangle){ 0, 0, imagePose.width, imagePose.height };
            }
            DrawTexturePro(imagePose, sourcePose, destination,
                           (Vector2){ 0, 0 }, 0, WHITE);
        } else if (texture.id == 0) {
            DrawText("Image introuvable: assets/anakin-skywalker.png", 25, 190, 22, ORANGE);
        }
        EndDrawing();
    }
    for (int i = 0; i < (int)(sizeof SABRE / sizeof SABRE[0]); i++) {
        if (texturesSabre[i].id != 0) UnloadTexture(texturesSabre[i]);
    }
    if (texture.id != 0) UnloadTexture(texture);
    CloseWindow();
    return 0;
}
