#include "raylib.h"
#include <math.h>
#include <stddef.h>
#include <stdlib.h>

#define LARGEUR 1000
#define HAUTEUR 700
#define DUREE_INTRO 10.0f

static float Borner(float valeur, float minimum, float maximum)
{
    if (valeur < minimum) return minimum;
    if (valeur > maximum) return maximum;
    return valeur;
}

static float Transition(float progression)
{
    progression = Borner(progression, 0, 1);
    return progression * progression * (3 - 2 * progression);
}

static void Braises_Dessiner(float temps, float largeurCarte)
{
    for (int i = 0; i < 80; i++) {
        float cycle = fmodf(temps * (15 + i % 17) + i * 37.0f, 170);
        float x = fmodf(i * 173.0f, largeurCarte) + sinf(temps * 0.7f + i) * 7;
        float y = i % 2 == 0 ? 230 - cycle : 690 - cycle;
        float opacite = sinf(cycle / 170 * PI) * 0.8f;
        DrawRectangle((int)x, (int)y, i % 2 + 1, i % 3 + 1,
                      Fade(i % 3 == 0 ? GOLD : ORANGE, opacite));
    }
}

static void Reflets_Dessiner(float temps, float largeurCarte)
{
    for (int i = 0; i < 28; i++) {
        float x = 245 + i * (largeurCarte - 490) / 28;
        float intensite = 0.025f + 0.025f * sinf(temps * 1.5f + i * 0.7f);
        DrawRectangle((int)x, 287, 48, 8, Fade(GOLD, intensite));
        DrawRectangle((int)x, 417, 48, 8, Fade(ORANGE, intensite));
    }
}

static void Bouillonnements_Dessiner(float temps, float largeurCarte)
{
    const Vector2 sources[] = {
        { 0.19f, 0.28f }, { 0.43f, 0.09f }, { 0.60f, 0.29f },
        { 0.77f, 0.26f }, { 0.19f, 0.78f }, { 0.40f, 0.86f },
        { 0.62f, 0.70f }, { 0.81f, 0.78f }
    };
    for (int i = 0; i < (int)(sizeof sources / sizeof sources[0]); i++) {
        float cycle = fmodf(temps * 0.48f + i * 0.37f, 1.0f);
        Vector2 position = { sources[i].x * largeurCarte, sources[i].y * HAUTEUR };
        float opacite = sinf(cycle * PI) * 0.45f;
        float rayon = 2 + cycle * 9;
        DrawRing(position, rayon, rayon + 1, 0, 360, 24, Fade(GOLD, opacite));
        DrawCircleV((Vector2){ position.x, position.y - sinf(cycle * PI) * 8 },
                    2, Fade(YELLOW, opacite));
        float fumee = fmodf(temps * 0.15f + i * 0.29f, 1.0f);
        Vector2 vapeur = { position.x + sinf(temps * 0.5f + i) * 6,
                           position.y - fumee * 38 };
        DrawCircleV(vapeur, 6 + fumee * 9,
                    Fade((Color){ 98, 62, 56, 255 }, sinf(fumee * PI) * 0.10f));
    }
}
typedef struct {
    int largeur;
    int hauteur;
    Color *original;
    Color *pixels;
    unsigned char *masque;
    Texture2D texture;
    float derniereImage;
} Lave;

static bool EstLave(Color couleur)
{
    return couleur.r > 160 && couleur.g > 70 &&
           couleur.b < 145 && couleur.r >= couleur.g;
}

static void Lave_Decharger(Lave *lave)
{
    if (lave->texture.id != 0) UnloadTexture(lave->texture);
    if (lave->original != NULL) UnloadImageColors(lave->original);
    free(lave->pixels);
    free(lave->masque);
    *lave = (Lave){ 0 };
}
static Lave Lave_Creer(Image image)
{
    Lave lave = { 0 };
    if (image.data == NULL) return lave;

    Image copie = ImageCopy(image);
    if (copie.data == NULL) return lave;
    ImageResizeNN(&copie, copie.width / 2, copie.height / 2);
    lave.largeur = copie.width;
    lave.hauteur = copie.height;
    int nombre = lave.largeur * lave.hauteur;
    lave.original = LoadImageColors(copie);
    UnloadImage(copie);
    lave.pixels = calloc((size_t)nombre, sizeof(Color));
    lave.masque = calloc((size_t)nombre, sizeof(unsigned char));
    if (!lave.original || !lave.pixels || !lave.masque) {
        Lave_Decharger(&lave);
        return lave;
    }

    for (int y = 0; y < lave.hauteur; y++) {
        for (int x = 0; x < lave.largeur; x++) {
            float u = (float)x / lave.largeur;
            float v = (float)y / lave.hauteur;
            bool pont = v >= 0.405f && v <= 0.595f;
            bool plateforme = (u <= 0.105f || u >= 0.895f) && v >= 0.255f && v <= 0.72f;
            int position = y * lave.largeur + x;
            lave.masque[position] = EstLave(lave.original[position]) && !pont && !plateforme;
        }
    }

    Image vide = GenImageColor(lave.largeur, lave.hauteur, BLANK);
    lave.texture = LoadTextureFromImage(vide);
    UnloadImage(vide);
    if (lave.texture.id == 0) {
        Lave_Decharger(&lave);
        return lave;
    }
    SetTextureFilter(lave.texture, TEXTURE_FILTER_POINT);
    lave.derniereImage = -1;
    return lave;
}

static void Lave_Animer(Lave *lave, float temps)
{
    if (lave->texture.id == 0) return;
    if (temps - lave->derniereImage < 1.0f / 24.0f) return;
    lave->derniereImage = temps;

    const Rectangle cascades[] = {
        { 0.144f, 0.0f, 0.022f, 0.205f },
        { 0.720f, 0.0f, 0.032f, 0.230f },
        { 0.531f, 0.780f, 0.034f, 0.217f },
        { 0.931f, 0.092f, 0.017f, 0.126f }
    };

    for (int y = 0; y < lave->hauteur; y++) {
        int mouvementX = (int)(sinf(y * 0.25f + temps * 1.6f) * 3);
        for (int x = 0; x < lave->largeur; x++) {
            int position = y * lave->largeur + x;
            if (!lave->masque[position]) continue;

            int sourceX = (int)Borner((float)(x + mouvementX), 0, lave->largeur - 1);
            int mouvementY = (int)(sinf(x * 0.16f - temps * 2) * 2);
            int sourceY = (int)Borner((float)(y + mouvementY), 0, lave->hauteur - 1);

            for (int i = 0; i < 4; i++) {
                Rectangle zone = cascades[i];
                int gauche = (int)(zone.x * lave->largeur);
                int haut = (int)(zone.y * lave->hauteur);
                int largeur = (int)(zone.width * lave->largeur);
                int hauteur = (int)(zone.height * lave->hauteur);
                if (x >= gauche && x < gauche + largeur && y >= haut && y < haut + hauteur) {
                    
                    int decalage = (int)(temps * 52);
                    int ligne = (y - haut - decalage) % hauteur;
                    
                    if (ligne < 0) ligne += hauteur;
                    sourceY = haut + ligne;
                    sourceX = x;
                    break;
                }
            }

            Color couleur = lave->original[sourceY * lave->largeur + sourceX];
           
            if (!EstLave(couleur)) couleur = lave->original[position];
            
            float lumiere = 1.0f + 0.06f * sinf(temps * 2 + y * 0.03f);
            couleur.r = (unsigned char)Borner(couleur.r * lumiere, 0, 255);
            couleur.g = (unsigned char)Borner(couleur.g * lumiere, 0, 255);
            couleur.a = 215;
            lave->pixels[position] = couleur;
        }
    }
    
    UpdateTexture(lave->texture, lave->pixels);
}

int main(void)
{
    InitWindow(LARGEUR, HAUTEUR, "Mustafar - Niveau 1");
    SetTargetFPS(60);

    const char *chemin = "assets/mustafar-map.png";
    if (!FileExists(chemin)) {
        chemin = TextFormat("%sassets/mustafar-map.png", GetApplicationDirectory());
    }
    Image decor = LoadImage(chemin);
    Texture2D carte = { 0 };
    Lave lave = { 0 };
    if (decor.data != NULL) {
        carte = LoadTextureFromImage(decor);
        
        lave = Lave_Creer(decor);
        UnloadImage(decor);
    }
    if (carte.id != 0) SetTextureFilter(carte, TEXTURE_FILTER_POINT);
    
    float largeurCarte = carte.id != 0
        ? (float)carte.width * HAUTEUR / carte.height : 2100;
    float maximum = fmaxf(0, largeurCarte - LARGEUR);
    Camera2D camera = { 0 };
    camera.zoom = 1;
    float tempsIntro = 0;
    float tempsDecor = 0;
    float defilement = 0;

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();
        
        tempsDecor += dt;
        if (IsKeyPressed(KEY_R)) tempsIntro = 0;
        if (tempsIntro < DUREE_INTRO) {
            tempsIntro = fminf(DUREE_INTRO, tempsIntro + dt);
            if (tempsIntro < 1) defilement = 0;
            else if (tempsIntro < 7) defilement = maximum * Transition((tempsIntro - 1) / 6);
            else if (tempsIntro < 8.5f) defilement = maximum;
            else defilement = maximum * (1 - Transition((tempsIntro - 8.5f) / 1.5f));
            if (IsKeyPressed(KEY_ENTER)) {
                tempsIntro = DUREE_INTRO;
                defilement = 0;
            }
        } else {
            if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) defilement += 700 * dt;
            if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) defilement -= 700 * dt;
            defilement += GetMouseWheelMove() * 100;
            defilement = Borner(defilement, 0, maximum);
        }
        camera.target.x = defilement;

        BeginDrawing();
        ClearBackground((Color){ 30, 16, 22, 255 });
        BeginMode2D(camera);
        if (carte.id != 0) {
          
            Lave_Animer(&lave, tempsDecor);
            DrawTexturePro(carte, (Rectangle){ 0, 0, carte.width, carte.height },
                           (Rectangle){ 0, 0, largeurCarte, HAUTEUR },
                           (Vector2){ 0, 0 }, 0, WHITE);
        
            if (lave.texture.id != 0) {
                DrawTexturePro(lave.texture,
                               (Rectangle){ 0, 0, lave.largeur, lave.hauteur },
                               (Rectangle){ 0, 0, largeurCarte, HAUTEUR },
                               (Vector2){ 0, 0 }, 0, WHITE);
            }
            Bouillonnements_Dessiner(tempsDecor, largeurCarte);
            Reflets_Dessiner(tempsDecor, largeurCarte);
            Braises_Dessiner(tempsDecor, largeurCarte);
        }
        EndMode2D();

        bool intro = tempsIntro < DUREE_INTRO;
        if (intro) {
            DrawRectangle(0, 0, LARGEUR, 58, BLACK);
            DrawRectangle(0, HAUTEUR - 58, LARGEUR, 58, BLACK);
            DrawText("NIVEAU 1 - MUSTAFAR", 25, 17, 24, GOLD);
            DrawText("Entree : passer l'introduction", 25, HAUTEUR - 37, 18, RAYWHITE);
            if (tempsIntro < 0.8f) {
                DrawRectangle(0, 0, LARGEUR, HAUTEUR, Fade(BLACK, 1 - tempsIntro / 0.8f));
            }
        } else {
            DrawRectangle(0, 0, LARGEUR, 44, Fade(BLACK, 0.86f));
            DrawText("MUSTAFAR", 20, 12, 22, GOLD);
            DrawText("Fleches / A-D : camera    Molette : defiler    R : revoir l'intro",
                     235, 16, 17, RAYWHITE);
            DrawRectangle(0, HAUTEUR - 30, LARGEUR, 30, Fade(BLACK, 0.7f));
            DrawText("Entree ennemie a gauche", 18, HAUTEUR - 23, 16, LIGHTGRAY);
            const char *arrivee = "Zone de defense a droite";
            DrawText(arrivee, LARGEUR - MeasureText(arrivee, 16) - 18,
                     HAUTEUR - 23, 16, LIGHTGRAY);
        }
        if (carte.id == 0) {
            DrawText("Image introuvable : assets/mustafar-map.png", 25, 110, 22, ORANGE);
        }
        EndDrawing();
    }

   
    Lave_Decharger(&lave);
    if (carte.id != 0) UnloadTexture(carte);
    CloseWindow();
    return 0;
}
