#include "raylib.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LARGEUR            1000
#define HAUTEUR            700
#define SOL_Y              560.0f

#define NB_DIRS_ECRAN      8
#define MAX_ANIMS          16
#define NOM_MAX            32

#define MAX_PLAGES         1024
#define MAX_BANDES         64
#define MAX_FRAMES_ANIM    1024
#define MAX_LIGNES_ANIM    8
#define GAP_LIGNES_DEFAUT  3
#define GAP_FRAMES_DEFAUT  9
#define GAP_AUTO           (-1)
#define HIST_MAX           64
#define DUREE_DEFAUT       0.08f

typedef enum {
    ANCRAGE_BAS,
    ANCRAGE_HAUT
} Ancrage;

typedef struct {
    char       nom[NOM_MAX];
    Rectangle *frames;
    int        nbFrames;
    int        nbParDir;
    bool       boucle;
    Ancrage    ancrage;
    float      duree;
} Animation;

typedef struct {
    char      nom[NOM_MAX];
    Texture2D texture;
    int       nbDirsStockees;
    float     echelle;
    Animation anims[MAX_ANIMS];
    int       nbAnims;
} Personnage;

typedef struct {
    const Personnage *perso;
    int   anim;
    int   direction;
    int   frame;
    float timer;
    bool  termine;
} Sprite;

typedef struct {
    int debut;
    int fin;
} Plage;

typedef struct {
    char    nom[NOM_MAX];
    int     lignes[MAX_LIGNES_ANIM];
    int     gaps[MAX_LIGNES_ANIM];
    int     nbLignes;
    bool    boucle;
    Ancrage ancrage;
    float   duree;
} SpecAnim;

static void InitialiserModeSecours(Personnage *p)
{
    memset(p, 0, sizeof(*p));
    strncpy(p->nom, "Mode Secours (Defaut)", NOM_MAX - 1);
    p->nbDirsStockees = 8;
    p->echelle = 4.0f;
    p->nbAnims = 1;

    strncpy(p->anims[0].nom, "animation_test", NOM_MAX - 1);
    p->anims[0].nbFrames = 8;
    p->anims[0].nbParDir = 1;
    p->anims[0].boucle = true;
    p->anims[0].duree = 0.2f;
    p->anims[0].frames = malloc(8 * sizeof(Rectangle));
    
    // Création de fausses frames pour dessiner un carré de test
    for(int i = 0; i < 8; i++) {
        p->anims[0].frames[i] = (Rectangle){ 0.0f, 0.0f, 32.0f, 32.0f };
    }

    // Création d'une texture vide unie pour éviter les crashs de rendu
    Image img = GenImageColor(64, 64, BLUE);
    p->texture = LoadTextureFromImage(img);
    UnloadImage(img);
}

static int Fusionner(const bool *occ, int n, int gapMax, Plage *out, int maxOut)
{
    int nb = 0;
    int i = 0;

    while (i < n) {
        if (!occ[i]) { i++; continue; }

        int debut = i;
        while (i < n && occ[i]) i++;
        int fin = i - 1;

        if (nb > 0 && debut - out[nb - 1].fin - 1 <= gapMax) {
            out[nb - 1].fin = fin;
        } else if (nb < maxOut) {
            out[nb].debut = debut;
            out[nb].fin = fin;
            nb++;
        }
    }
    return nb;
}

static int DetecterBandes(const Color *px, int w, int h, int gapLignes, Plage *bandes, int maxBandes)
{
    bool *occ = calloc((size_t)h, sizeof(bool));
    if (occ == NULL) return 0;

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            if (px[y * w + x].a > 0) { occ[y] = true; break; }
        }
    }
    int nb = Fusionner(occ, h, gapLignes, bandes, maxBandes);
    free(occ);
    return nb;
}

static void ColonnesOccupees(const Color *px, int w, Plage bande, bool *occ)
{
    for (int x = 0; x < w; x++) {
        occ[x] = false;
        for (int y = bande.debut; y <= bande.fin; y++) {
            if (px[y * w + x].a > 0) { occ[x] = true; break; }
        }
    }
}

static int GapAuto(const bool *occCols, int w)
{
    Plage plages[MAX_PLAGES];
    int n = Fusionner(occCols, w, 0, plages, MAX_PLAGES);
    if (n < 2) return GAP_FRAMES_DEFAUT;

    int hist[HIST_MAX] = { 0 };
    for (int i = 0; i < n - 1; i++) {
        int g = plages[i + 1].debut - plages[i].fin - 1;
        if (g >= HIST_MAX) g = HIST_MAX - 1;
        hist[g]++;
    }

    int meilleur = 1;
    for (int g = 2; g < HIST_MAX; g++) {
        if (hist[g] > hist[meilleur]) meilleur = g;
    }
    return meilleur - 1;
}

static int FramesDeBande(const Color *px, int w, Plage bande, int gapFrames, bool *occCols,
                         Rectangle *sortie, int maxSortie, int *gapUtilise)
{
    ColonnesOccupees(px, w, bande, occCols);

    int gap = (gapFrames < 0) ? GapAuto(occCols, w) : gapFrames;
    if (gapUtilise != NULL) *gapUtilise = gap;

    Plage plages[MAX_PLAGES];
    int n = Fusionner(occCols, w, gap, plages, MAX_PLAGES);

    int nb = 0;
    for (int i = 0; i < n && nb < maxSortie; i++) {
        int haut = -1;
        int bas = -1;
        for (int y = bande.debut; y <= bande.fin; y++) {
            bool occupee = false;
            for (int x = plages[i].debut; x <= plages[i].fin; x++) {
                if (px[y * w + x].a > 0) { occupee = true; break; }
            }
            if (occupee) {
                if (haut < 0) haut = y;
                bas = y;
            }
        }
        sortie[nb].x      = (float)plages[i].debut;
        sortie[nb].y      = (float)haut;
        sortie[nb].width  = (float)(plages[i].fin - plages[i].debut + 1);
        sortie[nb].height = (float)(bas - haut + 1);
        nb++;
    }
    return nb;
}

static int ParserLignes(char *liste, int *lignes, int *gaps, int max)
{
    int n = 0;
    for (char *tok = strtok(liste, ","); tok != NULL && n < max; tok = strtok(NULL, ",")) {
        int r = 0;
        int g = GAP_AUTO;
        if (sscanf(tok, "%d:%d", &r, &g) >= 1) {
            lignes[n] = r;
            gaps[n] = g;
            n++;
        }
    }
    return n;
}

bool Personnage_Charger(Personnage *p, const char *fichierChr)
{
    memset(p, 0, sizeof(*p));
    p->nbDirsStockees = 5;
    p->echelle = 4.0f;
    strncpy(p->nom, GetFileNameWithoutExt(fichierChr), NOM_MAX - 1);
    p->nom[NOM_MAX - 1] = '\0';

    char     chemin[256] = "";
    int      gapLignes = GAP_LIGNES_DEFAUT;
    int      gapFrames = GAP_AUTO;
    SpecAnim specs[MAX_ANIMS];
    int      nbSpecs = 0;

    FILE *f = fopen(fichierChr, "r");
    if (f == NULL) {
        TraceLog(LOG_WARNING, "SPRITE: impossible d'ouvrir %s -> Passage en mode secours", fichierChr);
        InitialiserModeSecours(p);
        return true; // Ne bloque plus le lancement !
    }

    char ligne[256];
    int  numLigne = 0;
    while (fgets(ligne, sizeof(ligne), f) != NULL) {
        numLigne++;

        char *diese = strchr(ligne, '#');
        if (diese != NULL) *diese = '\0';

        char *mots[16];
        int   nbMots = 0;
        for (char *m = strtok(ligne, " \t\r\n"); m != NULL && nbMots < 16; m = strtok(NULL, " \t\r\n")) {
            mots[nbMots++] = m;
        }
        if (nbMots == 0) continue;

        if (strcmp(mots[0], "name") == 0 && nbMots >= 2) {
            strncpy(p->nom, mots[1], NOM_MAX - 1);
            p->nom[NOM_MAX - 1] = '\0';
        } else if (strcmp(mots[0], "sheet") == 0 && nbMots >= 2) {
            strncpy(chemin, mots[1], sizeof(chemin) - 1);
            chemin[sizeof(chemin) - 1] = '\0';
        } else if (strcmp(mots[0], "directions") == 0 && nbMots >= 2) {
            p->nbDirsStockees = atoi(mots[1]);
        } else if (strcmp(mots[0], "scale") == 0 && nbMots >= 2) {
            p->echelle = (float)atof(mots[1]);
        } else if (strcmp(mots[0], "row_gap") == 0 && nbMots >= 2) {
            gapLignes = atoi(mots[1]);
        } else if (strcmp(mots[0], "frame_gap") == 0 && nbMots >= 2) {
            gapFrames = (strcmp(mots[1], "auto") == 0) ? GAP_AUTO : atoi(mots[1]);
        } else if (strcmp(mots[0], "anim") == 0 && nbMots >= 2) {
            if (nbSpecs >= MAX_ANIMS) continue;
            SpecAnim *s = &specs[nbSpecs];
            memset(s, 0, sizeof(*s));
            strncpy(s->nom, mots[1], NOM_MAX - 1);
            s->nom[NOM_MAX - 1] = '\0';
            s->boucle = true;
            s->ancrage = ANCRAGE_BAS;
            s->duree = DUREE_DEFAUT;

            for (int i = 2; i < nbMots; i++) {
                if (strcmp(mots[i], "rows") == 0 && i + 1 < nbMots) {
                    i++;
                    s->nbLignes = ParserLignes(mots[i], s->lignes, s->gaps, MAX_LIGNES_ANIM);
                } else if (strcmp(mots[i], "once") == 0) {
                    s->boucle = false;
                } else if (strcmp(mots[i], "top") == 0) {
                    s->ancrage = ANCRAGE_HAUT;
                } else if (strcmp(mots[i], "duree") == 0 && i + 1 < nbMots) {
                    i++;
                    s->duree = (float)atof(mots[i]);
                }
            }
            if (s->nbLignes > 0) nbSpecs++;
        }
    }
    fclose(f);

    if (chemin[0] == '\0' || p->nbDirsStockees < 1 || nbSpecs == 0) {
        TraceLog(LOG_WARNING, "SPRITE: Configuration incomplète -> Passage en mode secours");
        InitialiserModeSecours(p);
        return true;
    }

    Image img = LoadImage(chemin);
    if (img.data == NULL) {
        TraceLog(LOG_WARNING, "SPRITE: Image introuvable -> Passage en mode secours");
        InitialiserModeSecours(p);
        return true;
    }

    Color *px = LoadImageColors(img);
    int w = img.width;
    int h = img.height;

    Plage     bandes[MAX_BANDES];
    int       nbBandes = DetecterBandes(px, w, h, gapLignes, bandes, MAX_BANDES);
    bool     *occCols = malloc((size_t)w * sizeof(bool));
    Rectangle tmp[MAX_FRAMES_ANIM];

    for (int a = 0; a < nbSpecs; a++) {
        if (p->nbAnims >= MAX_ANIMS) break;

        const SpecAnim *s = &specs[a];
        int  total = 0;
        bool ok = (occCols != NULL);

        for (int r = 0; ok && r < s->nbLignes; r++) {
            int idx = s->lignes[r] - 1;
            if (idx < 0 || idx >= nbBandes) { ok = false; break; }
            int gap = (s->gaps[r] != GAP_AUTO) ? s->gaps[r] : gapFrames;
            total += FramesDeBande(px, w, bandes[idx], gap, occCols,
                                   tmp + total, MAX_FRAMES_ANIM - total, NULL);
        }
        if (!ok || total == 0 || total % p->nbDirsStockees != 0) continue;

        Animation *an = &p->anims[p->nbAnims];
        strncpy(an->nom, s->nom, NOM_MAX - 1);
        an->nom[NOM_MAX - 1] = '\0';
        an->frames = malloc((size_t)total * sizeof(Rectangle));
        if (an->frames == NULL) continue;
        memcpy(an->frames, tmp, (size_t)total * sizeof(Rectangle));
        an->nbFrames = total;
        an->nbParDir = total / p->nbDirsStockees;
        an->boucle = s->boucle;
        an->ancrage = s->ancrage;
        an->duree = s->duree;
        p->nbAnims++;
    }

    free(occCols);
    UnloadImageColors(px);

    if (p->nbAnims == 0) {
        UnloadImage(img);
        InitialiserModeSecours(p);
        return true;
    }

    p->texture = LoadTextureFromImage(img);
    SetTextureFilter(p->texture, TEXTURE_FILTER_POINT);
    UnloadImage(img);

    return true;
}

void Personnage_Decharger(Personnage *p)
{
    for (int i = 0; i < p->nbAnims; i++) {
        free(p->anims[i].frames);
        p->anims[i].frames = NULL;
    }
    p->nbAnims = 0;
    if (p->texture.id != 0) UnloadTexture(p->texture);
    p->texture.id = 0;
}

int Personnage_ChercherAnim(const Personnage *p, const char *nom)
{
    for (int i = 0; i < p->nbAnims; i++) {
        if (strcmp(p->anims[i].nom, nom) == 0) return i;
    }
    return -1;
}

Sprite Sprite_Creer(const Personnage *p)
{
    Sprite s;
    memset(&s, 0, sizeof(s));
    s.perso = p;
    return s;
}

void Sprite_Rejouer(Sprite *s)
{
    s->frame = 0;
    s->timer = 0.0f;
    s->termine = false;
}

void Sprite_Jouer(Sprite *s, const char *nomAnim)
{
    int i = Personnage_ChercherAnim(s->perso, nomAnim);
    if (i < 0) return;
    if (i == s->anim && !s->termine) return;
    s->anim = i;
    Sprite_Rejouer(s);
}

void Sprite_Direction(Sprite *s, int direction)
{
    s->direction = ((direction % NB_DIRS_ECRAN) + NB_DIRS_ECRAN) % NB_DIRS_ECRAN;
}

void Sprite_MettreAJour(Sprite *s, float dt)
{
    const Animation *a = &s->perso->anims[s->anim];
    if (s->termine) return;

    s->timer += dt;
    while (s->timer >= a->duree) {
        s->timer -= a->duree;
        if (s->frame + 1 < a->nbParDir) {
            s->frame++;
        } else if (a->boucle) {
            s->frame = 0;
        } else {
            s->termine = true;
            break;
        }
    }
}

Rectangle Sprite_FrameCourante(const Sprite *s, bool *miroir)
{
    const Animation *a = &s->perso->anims[s->anim];
    int  dir = s->direction;
    bool m = false;

    if (s->perso->nbDirsStockees == 5) {
        if (dir > 4) { dir = 8 - dir; m = true; }
    } else if (s->perso->nbDirsStockees != NB_DIRS_ECRAN) {
        dir = dir % s->perso->nbDirsStockees;
    }

    int frame = s->frame;
    if (frame >= a->nbParDir) frame = a->nbParDir - 1;

    if (miroir != NULL) *miroir = m;
    return a->frames[dir * a->nbParDir + frame];
}

void Sprite_Dessiner(const Sprite *s, Vector2 position)
{
    const Animation *a = &s->perso->anims[s->anim];
    bool      miroir = false;
    Rectangle src = Sprite_FrameCourante(s, &miroir);

    Rectangle source = src;
    if (miroir) source.width = -source.width;

    float e = s->perso->echelle;
    Rectangle dest;
    dest.width  = src.width * e;
    dest.height = src.height * e;
    dest.x = position.x - dest.width / 2.0f;
    dest.y = (a->ancrage == ANCRAGE_BAS) ? position.y - dest.height : position.y;

    DrawTexturePro(s->perso->texture, source, dest, (Vector2){ 0.0f, 0.0f }, 0.0f, WHITE);
}

int main(int argc, char **argv)
{
    const char *fichier = (argc > 1) ? argv[1] : "characters/vader.chr";

    InitWindow(LARGEUR, HAUTEUR, "Visionneuse de personnages");
    SetTargetFPS(60);

    Personnage perso;
    Personnage_Charger(&perso, fichier);

    Sprite sprite = Sprite_Creer(&perso);
    bool   lecture = true;

    while (!WindowShouldClose()) {
        for (int i = 0; i < perso.nbAnims && i < 9; i++) {
            if (IsKeyPressed(KEY_ONE + i)) Sprite_Jouer(&sprite, perso.anims[i].nom);
        }
        Animation *a = &perso.anims[sprite.anim];

        if (IsKeyPressed(KEY_UP))   Sprite_Direction(&sprite, sprite.direction + 1);
        if (IsKeyPressed(KEY_DOWN)) Sprite_Direction(&sprite, sprite.direction - 1);
        if (IsKeyPressed(KEY_RIGHT)) {
            lecture = false;
            sprite.termine = false;
            sprite.frame = (sprite.frame + 1) % a->nbParDir;
        }
        if (IsKeyPressed(KEY_LEFT)) {
            lecture = false;
            sprite.termine = false;
            sprite.frame = (sprite.frame + a->nbParDir - 1) % a->nbParDir;
        }
        if (IsKeyPressed(KEY_SPACE)) lecture = !lecture;
        if (IsKeyPressed(KEY_R))     Sprite_Rejouer(&sprite);
        if (IsKeyPressed(KEY_TAB))   a->ancrage = (a->ancrage == ANCRAGE_BAS) ? ANCRAGE_HAUT : ANCRAGE_BAS;

        float molette = GetMouseWheelMove();
        if (molette != 0.0f) {
            perso.echelle += molette * 0.5f;
            if (perso.echelle < 1.0f) perso.echelle = 1.0f;
        }

        if (lecture) {
            Sprite_MettreAJour(&sprite, GetFrameTime());
            if (sprite.termine) Sprite_Rejouer(&sprite);
        }

        bool      miroir = false;
        Rectangle src = Sprite_FrameCourante(&sprite, &miroir);

        BeginDrawing();
            ClearBackground((Color){ 60, 60, 60, 255 });
            DrawLine(300, (int)SOL_Y, 700, (int)SOL_Y, Fade(YELLOW, 0.5f));
            Sprite_Dessiner(&sprite, (Vector2){ LARGEUR / 2.0f, SOL_Y });

            DrawText(TextFormat("Personnage : %s", perso.nom), 10, 10, 20, RAYWHITE);
            DrawText(TextFormat("Animation  : %s  (%s)", a->nom, a->boucle ? "boucle" : "une fois"),
                     10, 35, 20, RAYWHITE);
            DrawText(TextFormat("Direction  : %d / 7 %s   (haut / bas)", sprite.direction,
                                miroir ? "(miroir)" : ""), 10, 60, 20, RAYWHITE);
            DrawText(TextFormat("Frame      : %d / %d   (gauche / droite)", sprite.frame, a->nbParDir - 1),
                     10, 85, 20, RAYWHITE);
            DrawText(TextFormat("Rectangle  : x=%d y=%d w=%d h=%d", (int)src.x, (int)src.y,
                                (int)src.width, (int)src.height), 10, 110, 20, YELLOW);
            DrawText(TextFormat("Lecture : %s (espace)   Ancrage : %s (tab)   Zoom : x%.1f (molette)",
                                lecture ? "ON" : "OFF",
                                a->ancrage == ANCRAGE_BAS ? "pieds" : "tete", perso.echelle),
                     10, 135, 20, RAYWHITE);

            for (int i = 0; i < perso.nbAnims; i++) {
                DrawText(TextFormat("%d  %s", i + 1, perso.anims[i].nom), 760, 10 + 25 * i, 20,
                         (i == sprite.anim) ? YELLOW : RAYWHITE);
            }
        EndDrawing();
    }

    Personnage_Decharger(&perso);
    CloseWindow();
    return 0;
}