#include "raylib.h"
#include <stddef.h>

#define LARGEUR 1000
#define HAUTEUR 700

typedef enum {
    ECRAN_MENU,
    ECRAN_CAMP,
    ECRAN_MODE,
    ECRAN_CREDITS
} Ecran;

#define IMAGE_MENU "assets/title-screen.png"
#define MUSIQUE_MENU "assets/menu.mp3"

static void Camp_Dessiner(Texture2D image, int selection, const char *camp)
{
    const char *noms[] = { "JEDI", "SITH" };
    const Color couleurs[] = { SKYBLUE, RED };
    const Rectangle portraits[] = {
        { 105, 343, 50, 67 }, // Luke
        { 100, 289, 80, 65 }  // Dark Vador
    };
    const Vector2 origine = { 0, 0 };
    const Rectangle cadre = { 340, 143, 320, 342 };
    const Rectangle source = portraits[selection];
    Color couleur = couleurs[selection];

    DrawText("CHOOSE YOUR SIDE", 500 - MeasureText("CHOOSE YOUR SIDE", 38) / 2,
             65, 38, GOLD);
    DrawRectangleRec(cadre, BLACK);
    DrawRectangleLinesEx(cadre, 3, couleur);

    if (image.id != 0) {
        float echelle = 4.0f;
        Rectangle destination = {
            500 - source.width * echelle / 2,
            308 - source.height * echelle / 2,
            source.width * echelle,
            source.height * echelle
        };
        DrawTexturePro(image, source, destination, origine, 0, WHITE);
    } else {
        const char *erreur = "Missing assets/title-screen.png";
        DrawText(erreur, 500 - MeasureText(erreur, 17) / 2, 305, 17, LIGHTGRAY);
    }

    DrawText("<", 267, 276, 48, couleur);
    DrawText(">", 706, 276, 48, couleur);
    DrawText(noms[selection], 500 - MeasureText(noms[selection], 34) / 2,
             505, 34, couleur);
    if (camp) {
        const char *message = TextFormat("SIDE SELECTED: %s", camp);
        DrawText(message, 500 - MeasureText(message, 22) / 2, 560, 22, GOLD);
    }

    const char *aide = "LEFT / RIGHT: SELECT    ENTER: CONFIRM    ESC: BACK";
    DrawText(aide, (LARGEUR - MeasureText(aide, 18)) / 2, 630, 18, LIGHTGRAY);
}

static void Menu_Dessiner(Texture2D image, Texture2D portraits, Texture2D logoSuper, Ecran ecran, int selection, const char *camp, float tempsIntro, int mode)
{
    const Vector2 origine = { 0, 0 };
    const char *choix[] = { "START GAME", "CREDITS", "QUIT" };

    ClearBackground(BLACK);
    if (image.id != 0) {
        for (int y = 0; y < HAUTEUR; y += 512) {
            for (int x = 0; x < LARGEUR; x += 512) {
                DrawTexturePro(image, (Rectangle){ 0, 0, 256, 256 },
                               (Rectangle){ x, y, 512, 512 }, origine, 0, WHITE);
            }
        }
    }

    if (ecran == ECRAN_CAMP) {
        Camp_Dessiner(portraits, selection, camp);
        const char *nomMode = mode == 0 ? "SOLO MODE" : "1 VS 1";
        DrawText(nomMode, (LARGEUR - MeasureText(nomMode, 20)) / 2, 24, 20, LIGHTGRAY);
        return;
    }

    if (ecran == ECRAN_CREDITS) {
        DrawText("CREDITS", 500 - MeasureText("CREDITS", 42) / 2, 150, 42, GOLD);
        DrawText("GAME CREATED BY", 500 - MeasureText("GAME CREATED BY", 26) / 2,
                 260, 26, RAYWHITE);
        DrawText("Mambaye and Stephane",
                 500 - MeasureText("Mambaye and Stephane", 36) / 2, 320, 36, SKYBLUE);
        DrawText("ESC / ENTER: BACK", 500 - MeasureText("ESC / ENTER: BACK", 20) / 2,
                 590, 20, LIGHTGRAY);
        return;
    }

    if (ecran == ECRAN_MODE) {
        const char *titre = "CHOOSE GAME MODE";
        const char *modes[] = { "SOLO MODE", "1 VS 1" };
        DrawText(titre, 500 - MeasureText(titre, 38) / 2, 160, 38, GOLD);
        for (int i = 0; i < 2; i++) {
            Rectangle cadre = { 300, 300 + i * 80, 400, 58 };
            DrawRectangleRec(cadre, BLACK);
            DrawRectangleLinesEx(cadre, 2, selection == i ? SKYBLUE : DARKBLUE);
            DrawText(modes[i], 500 - MeasureText(modes[i], 30) / 2,
                     (int)cadre.y + 14, 30, selection == i ? GOLD : RAYWHITE);
        }
        const char *aideMode = "UP / DOWN: SELECT    ENTER: CONFIRM    ESC: BACK";
        DrawText(aideMode, 500 - MeasureText(aideMode, 18) / 2, 630, 18, LIGHTGRAY);
        return;
    }

    if (image.id != 0) {
        DrawTexturePro(image, (Rectangle){ 0, 272, 256, 224 },
                       (Rectangle){ 24, 125, 488, 427 }, origine, 0, WHITE);
    }

    float progression = (tempsIntro - 0.3f) / 2.2f;
    if (progression < 0.0f) progression = 0.0f;
    if (progression > 1.0f) progression = 1.0f;
    float restant = 1.0f - progression;
    float largeurSuper = (float)MeasureText("DEFENSE", 58);
    float echelleSuper = largeurSuper / 80.0f;
    float xSuper = 750.0f - largeurSuper / 2.0f
                 + 400.0f * restant * restant;
    float ySuper = 222.0f - 44.0f * echelleSuper;
    const int largeurParLettre[] = { 0, 18, 31, 44, 58, 80 };
    int lettres = (int)(progression * 5.0f);
    int largeurVisible = largeurParLettre[lettres];
    if (logoSuper.id != 0 && largeurVisible > 0) {
        DrawTexturePro(logoSuper, (Rectangle){ 0, 0, largeurVisible, 44 },
                       (Rectangle){ xSuper, ySuper, largeurVisible * echelleSuper, 44 * echelleSuper },
                       origine, 0, WHITE);
    }

    float fondu = (tempsIntro - 2.5f) / 0.8f;
    if (fondu < 0.0f) fondu = 0.0f;
    if (fondu > 1.0f) fondu = 1.0f;
    const char *lignes[] = { "TOWER", "DEFENSE" };
    for (int ligne = 0; ligne < 2; ligne++) {
        const char *texte = lignes[ligne];
        int x = 750 - MeasureText(texte, 58) / 2;
        int y = 222 + ligne * 65;
        DrawText(texte, x + 4, y + 4, 58, Fade(DARKBLUE, fondu));
        DrawText(texte, x, y, 58, Fade(SKYBLUE, fondu));
        DrawText(texte, x, y - 2, 58, Fade(RAYWHITE, fondu));
    }

    if (tempsIntro < 3.5f) return;

    for (int i = 0; i < 3; i++) {
        Rectangle cadre = { 588, 390 + 64 * i, 328, 50 };
        Color couleur = i == selection ? GOLD : RAYWHITE;

        DrawRectangleRec(cadre, BLACK);
        DrawRectangleLinesEx(cadre, 2, i == selection ? SKYBLUE : DARKBLUE);
        DrawText(choix[i], 752 - MeasureText(choix[i], 26) / 2,
                 (int)cadre.y + 12, 26, couleur);
        if (i == selection) DrawText(">", 605, (int)cadre.y + 12, 26, couleur);
    }

    const char *aide = "UP / DOWN: SELECT    ENTER: CONFIRM";
    DrawText(aide, (LARGEUR - MeasureText(aide, 18)) / 2, 630, 18, LIGHTGRAY);
}

int main(void)
{
    InitWindow(LARGEUR, HAUTEUR, "Super Tower Defense");
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);

    const char *cheminImage = IMAGE_MENU;
    if (!FileExists(cheminImage)) {
        cheminImage = TextFormat("%s%s", GetApplicationDirectory(), IMAGE_MENU);
    }
    Image planche = LoadImage(cheminImage);
    Texture2D image = { 0 };
    if (planche.data != NULL) {
        image = LoadTextureFromImage(planche);
        UnloadImage(planche);
    }
    if (image.id != 0) SetTextureFilter(image, TEXTURE_FILTER_POINT);

    const char *cheminPortraits = "assets/portraits.png";
    if (!FileExists(cheminPortraits)) {
        cheminPortraits = TextFormat("%sassets/portraits.png", GetApplicationDirectory());
    }
    Texture2D portraits = LoadTexture(cheminPortraits);
    if (portraits.id != 0) SetTextureFilter(portraits, TEXTURE_FILTER_POINT);

    Texture2D logoSuper = { 0 };
    Image sourcePortraits = LoadImage(cheminPortraits);
    if (sourcePortraits.data != NULL) {
        Image logo = ImageFromImage(sourcePortraits, (Rectangle){ 272, 272, 80, 44 });
        ImageColorReplace(&logo, BLACK, BLANK);
        logoSuper = LoadTextureFromImage(logo);
        if (logoSuper.id != 0) SetTextureFilter(logoSuper, TEXTURE_FILTER_POINT);
        UnloadImage(logo);
        UnloadImage(sourcePortraits);
    }

    InitAudioDevice();
    Music ost = { 0 };
    if (IsAudioDeviceReady()) {
        const char *chemin = MUSIQUE_MENU;
        if (!FileExists(chemin)) {
            chemin = TextFormat("%s%s", GetApplicationDirectory(), MUSIQUE_MENU);
        }
        ost = LoadMusicStream(chemin);
        if (ost.stream.buffer != NULL) {
            ost.looping = true;
            SetMusicVolume(ost, 0.45f);
            PlayMusicStream(ost);
        }
    }

    Ecran ecran = ECRAN_MENU;
    int selection = 0;
    int mode = 0;
    const char *camp = NULL;
    float tempsIntro = 0.0f;

    while (!WindowShouldClose()) {
        if (ost.stream.buffer != NULL) UpdateMusicStream(ost);

        if (tempsIntro < 3.5f) {
            tempsIntro += GetFrameTime();
            if (IsKeyPressed(KEY_ENTER)) tempsIntro = 3.5f;
        } else if (IsKeyPressed(KEY_ESCAPE) && ecran != ECRAN_MENU) {
            if (ecran == ECRAN_CAMP) {
                ecran = ECRAN_MODE;
                selection = mode;
            } else {
                selection = ecran == ECRAN_CREDITS ? 1 : 0;
                ecran = ECRAN_MENU;
            }
        } else if (ecran == ECRAN_CREDITS) {
            if (IsKeyPressed(KEY_ENTER)) {
                ecran = ECRAN_MENU;
                selection = 1;
            }
        } else {
            if (ecran == ECRAN_CAMP) {
                if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_RIGHT)) {
                    selection = 1 - selection;
                    camp = NULL;
                }
            } else {
                int nombre = ecran == ECRAN_MENU ? 3 : 2;
                if (IsKeyPressed(KEY_UP)) selection = (selection + nombre - 1) % nombre;
                if (IsKeyPressed(KEY_DOWN)) selection = (selection + 1) % nombre;
            }

            if (IsKeyPressed(KEY_ENTER)) {
                if (ecran == ECRAN_CAMP) {
                    camp = selection == 0 ? "JEDI" : "SITH";
                } else if (ecran == ECRAN_MODE) {
                    mode = selection;
                    selection = 0;
                    camp = NULL;
                    ecran = ECRAN_CAMP;
                } else if (selection == 0) {
                    ecran = ECRAN_MODE;
                    selection = mode;
                } else if (selection == 1) {
                    ecran = ECRAN_CREDITS;
                } else {
                    break;
                }
            }
        }

        BeginDrawing();
        Menu_Dessiner(image, portraits, logoSuper, ecran, selection, camp, tempsIntro, mode);
        EndDrawing();
    }

    if (image.id != 0) UnloadTexture(image);
    if (portraits.id != 0) UnloadTexture(portraits);
    if (logoSuper.id != 0) UnloadTexture(logoSuper);
    if (ost.stream.buffer != NULL) UnloadMusicStream(ost);
    if (IsAudioDeviceReady()) CloseAudioDevice();
    CloseWindow();
    return 0;
}
