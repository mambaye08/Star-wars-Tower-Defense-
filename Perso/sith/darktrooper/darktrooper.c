#include "raylib.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define LARGEUR        1000
#define HAUTEUR        700
#define IMAGE          "assets/darktrooper.png"
#define ECHELLE        5.0f
#define NB_DIRS        5
#define NB_DIRS_ECRAN  8
#define MAX_ANIMS      8
#define MAX_PLAGES     1024
#define MAX_BANDES     64
#define MAX_FRAMES     1024
#define GAP_LIGNES     3
#define LARGEUR_MIN    3

typedef struct {
    const char *nom;
    int         lignes[4];
    int         nbLignes;
    bool        boucle;
    float       duree;
    int         gap;
    int         pas;
    int         x0;
} DefAnim;

static const DefAnim DEFS[] = {
    { "IDLE",    { 1 },    1, true,  0.12f, 0, 0, 0 },
    { "MARCHE",  { 2 },    1, true,  0.08f, 0, 0, 0 },
    { "ATTAQUE", { 3 },    1, false, 0.09f, 0, 0, 0 },
    { "MORT",    { 4, 5 }, 2, false, 0.10f, 0, 0, 0 },
    { "DISPARITION", { 4, 5 }, 2, false, 1.20f, 0, 0, 0 }
};

#define NB_DEFS ((int)(sizeof(DEFS) / sizeof(DEFS[0])))

typedef struct {
    const char *nom;
    Rectangle  *frames;
    int         nbParDir;
    bool        boucle;
    float       duree;
    bool        ancrageHaut;
} Animation;

typedef struct {
    Texture2D texture;
    Animation anims[MAX_ANIMS];
    int       nbAnims;
    float     echelle;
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

static int DetecterBandes(const Color *px, int w, int h, Plage *bandes, int maxBandes)
{
    bool *occ = calloc((size_t)h, sizeof(bool));
    if (occ == NULL) return 0;

    for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
            if (px[y * w + x].a > 0) { occ[y] = true; break; }
        }
    }
    int nb = Fusionner(occ, h, GAP_LIGNES, bandes, maxBandes);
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

static int FramesDeBande(const Color *px, int w, Plage bande, int gap, int pas, int x0, bool *occCols, Rectangle *sortie, int maxSortie)
{
    ColonnesOccupees(px, w, bande, occCols);

    Plage plages[MAX_PLAGES];
    int n = 0;
    if (pas > 0) {
        for (int c = x0; c < w && n < MAX_PLAGES; c += pas) {
            int fin = (c + pas < w) ? c + pas : w;
            int debut = -1;
            int dernier = -1;
            for (int x = c; x < fin; x++) {
                if (occCols[x]) {
                    if (debut < 0) debut = x;
                    dernier = x;
                }
            }
            if (debut >= 0) {
                plages[n].debut = debut;
                plages[n].fin = dernier;
                n++;
            }
        }
    } else {
        n = Fusionner(occCols, w, gap, plages, MAX_PLAGES);
    }

    int nb = 0;
    for (int i = 0; i < n && nb < maxSortie; i++) {
        if (plages[i].fin - plages[i].debut + 1 < LARGEUR_MIN) continue;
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

static bool Personnage_Charger(Personnage *p)
{
    memset(p, 0, sizeof(*p));
    p->echelle = ECHELLE;

    const char *chemin = IMAGE;
    if (!FileExists(chemin)) {
        chemin = TextFormat("%s%s", GetApplicationDirectory(), IMAGE);
    }
    Image img = LoadImage(chemin);
    if (img.data == NULL) {
        TraceLog(LOG_ERROR, "Image introuvable : %s", IMAGE);
        return false;
    }
    Color *px = LoadImageColors(img);
    if (px == NULL) {
        UnloadImage(img);
        return false;
    }
    int w = img.width;
    int h = img.height;

    Plage     bandes[MAX_BANDES];
    int       nbBandes = DetecterBandes(px, w, h, bandes, MAX_BANDES);
    bool     *occCols = malloc((size_t)w * sizeof(bool));
    Rectangle tmp[MAX_FRAMES];

    for (int a = 0; occCols != NULL && a < NB_DEFS; a++) {
        const DefAnim *d = &DEFS[a];
        int total = 0;

        for (int r = 0; r < d->nbLignes; r++) {
            int idx = d->lignes[r] - 1;
            if (idx < nbBandes) {
                total += FramesDeBande(px, w, bandes[idx], d->gap, d->pas, d->x0, occCols, tmp + total, MAX_FRAMES - total);
            }
        }
        if (total == 0 || total % NB_DIRS != 0) {
            TraceLog(LOG_ERROR, "Animation %s : %d frames, pas un multiple de %d", d->nom, total, NB_DIRS);
            continue;
        }

        Animation *an = &p->anims[p->nbAnims];
        an->nom = d->nom;
        an->frames = malloc((size_t)total * sizeof(Rectangle));
        if (an->frames == NULL) continue;
        memcpy(an->frames, tmp, (size_t)total * sizeof(Rectangle));
        an->nbParDir = total / NB_DIRS;
        if (strcmp(d->nom, "DISPARITION") == 0) {
            for (int dir = 0; dir < NB_DIRS; dir++) {
                an->frames[dir] = tmp[(dir + 1) * an->nbParDir - 1];
            }
            an->nbParDir = 1;
        }
        an->boucle = d->boucle;
        an->duree = d->duree;
        p->nbAnims++;
    }

    free(occCols);
    UnloadImageColors(px);

    if (p->nbAnims == 0) {
        UnloadImage(img);
        return false;
    }

    p->texture = LoadTextureFromImage(img);
    SetTextureFilter(p->texture, TEXTURE_FILTER_POINT);
    UnloadImage(img);
    return true;
}

static void Personnage_Decharger(Personnage *p)
{
    for (int i = 0; i < p->nbAnims; i++) free(p->anims[i].frames);
    UnloadTexture(p->texture);
}

static int Personnage_ChercherAnim(const Personnage *p, const char *nom)
{
    for (int i = 0; i < p->nbAnims; i++) {
        if (strcmp(p->anims[i].nom, nom) == 0) return i;
    }
    return -1;
}

static Sprite Sprite_Creer(const Personnage *p)
{
    Sprite s;
    memset(&s, 0, sizeof(s));
    s.perso = p;
    return s;
}

static void Sprite_Jouer(Sprite *s, const char *nomAnim)
{
    int i = Personnage_ChercherAnim(s->perso, nomAnim);
    if (i < 0) return;
    if (i == s->anim && !s->termine) return;
    s->anim = i;
    s->frame = 0;
    s->timer = 0.0f;
    s->termine = false;
}

static void Sprite_Direction(Sprite *s, int direction)
{
    s->direction = ((direction % NB_DIRS_ECRAN) + NB_DIRS_ECRAN) % NB_DIRS_ECRAN;
}

static void Sprite_MettreAJour(Sprite *s, float dt)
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

static void Sprite_Rejouer(Sprite *s)
{
    s->frame = 0;
    s->timer = 0.0f;
    s->termine = false;
}

static Rectangle FrameCourante(const Sprite *s, bool *miroir)
{
    const Animation *a = &s->perso->anims[s->anim];
    int dir = s->direction;
    int frame = s->frame;
    *miroir = false;

    if (dir > 4) { dir = 8 - dir; *miroir = true; }
    if (frame >= a->nbParDir) frame = a->nbParDir - 1;

    return a->frames[dir * a->nbParDir + frame];
}

static void Sprite_Dessiner(const Sprite *s, Vector2 position, Color teinte)
{
    const Animation *a = &s->perso->anims[s->anim];
    bool      miroir = false;
    Rectangle src = FrameCourante(s, &miroir);

    Rectangle source = src;
    if (miroir) source.width = -source.width;

    float e = s->perso->echelle;
    Rectangle dest;
    dest.width  = src.width * e;
    dest.height = src.height * e;
    dest.x = position.x - dest.width / 2.0f;
    dest.y = a->ancrageHaut ? position.y : position.y - dest.height;

    if (strcmp(a->nom, "DISPARITION") == 0) {
        if (s->termine) return;
        float progression = s->timer / a->duree;
        const int bloc = 4;
        for (int y = 0; y < (int)src.height; y += bloc) {
            for (int x = 0; x < (int)src.width; x += bloc) {
                unsigned int index = (unsigned int)(x * 73 + y * 151);
                float retard = (index % 13) / 13.0f * 0.28f;
                float temps = progression - 0.18f - retard;
                float largeur = src.width - x < bloc ? src.width - x : bloc;
                float hauteur = src.height - y < bloc ? src.height - y : bloc;
                float fraction = temps > 0 ? temps / 0.54f : 0;
                if (fraction >= 1) continue;
                float decalageX = ((int)(index % 17) - 8) * fraction * e * 0.6f;
                float decalageY = fraction * fraction * e * 6;
                float taille = 1.0f - fraction;
                Rectangle morceau = { src.x + x, src.y + y, largeur, hauteur };
                Rectangle position = {
                    dest.x + x * e + decalageX,
                    dest.y + y * e + decalageY,
                    largeur * e * taille,
                    hauteur * e * taille
                };
                DrawTexturePro(s->perso->texture, morceau, position,
                               (Vector2){ 0, 0 }, 0, teinte);
            }
        }
        return;
    }
    DrawTexturePro(s->perso->texture, source, dest, (Vector2){ 0.0f, 0.0f }, 0.0f, teinte);
}

static void Visionneuse(Personnage *perso, Sprite *sprite, bool *lecture)
{

    for (int i = 0; i < perso->nbAnims && i < 9; i++) {
        if (IsKeyPressed(KEY_ONE + i)) {
            Sprite_Jouer(sprite, perso->anims[i].nom);
            Sprite_Rejouer(sprite);
        }
    }
    Animation *a = &perso->anims[sprite->anim];

    if (IsKeyPressed(KEY_SPACE)) *lecture = !*lecture;
    if (IsKeyPressed(KEY_TAB))   a->ancrageHaut = !a->ancrageHaut;

    float molette = GetMouseWheelMove();
    if (molette != 0.0f) {
        perso->echelle += molette * 0.5f;
        if (perso->echelle < 1.0f) perso->echelle = 1.0f;
    }

    if (*lecture) {
        Sprite_MettreAJour(sprite, GetFrameTime());
        if (sprite->termine) {
            const char *nom = perso->anims[sprite->anim].nom;
            if (strcmp(nom, "MORT") == 0) {
                Sprite_Jouer(sprite, "DISPARITION");
            } else if (strcmp(nom, "DISPARITION") != 0) {
                Sprite_Rejouer(sprite);
            }
        }
    }

    bool      miroir = false;
    Rectangle src = FrameCourante(sprite, &miroir);
    a = &perso->anims[sprite->anim];

    BeginDrawing();
        ClearBackground((Color){ 60, 60, 60, 255 });
        DrawLine(300, 560, 700, 560, Fade(YELLOW, 0.5f));
        Sprite_Dessiner(sprite, (Vector2){ LARGEUR / 2.0f, 560.0f }, WHITE);

        DrawText("Personnage : Darktrooper", 10, 10, 20, RAYWHITE);
        DrawText(TextFormat("Animation  : %s  (%s)", a->nom, a->boucle ? "boucle" : "une fois"),
                 10, 35, 20, RAYWHITE);
        DrawText(TextFormat("Direction  : %d / 7 %s", sprite->direction,
                            miroir ? "(miroir)" : ""), 10, 60, 20, RAYWHITE);
        DrawText(TextFormat("Frame      : %d / %d", sprite->frame, a->nbParDir - 1),
                 10, 85, 20, RAYWHITE);
        DrawText(TextFormat("Rectangle  : x=%d y=%d w=%d h=%d", (int)src.x, (int)src.y,
                            (int)src.width, (int)src.height), 10, 110, 20, YELLOW);
        DrawText(TextFormat("Lecture : %s (espace)   Ancrage : %s (tab)   Zoom : x%.1f (molette)",
                            *lecture ? "ON" : "OFF", a->ancrageHaut ? "tete" : "pieds", perso->echelle),
                 10, 135, 20, RAYWHITE);

        for (int i = 0; i < perso->nbAnims; i++) {
            DrawText(TextFormat("%d  %s", i + 1, perso->anims[i].nom), 760, 10 + 25 * i, 20,
                     (i == sprite->anim) ? YELLOW : RAYWHITE);
        }
    EndDrawing();
}

int main(void)
{
    InitWindow(LARGEUR, HAUTEUR, "Darktrooper - Animations");
    SetTargetFPS(60);

    Personnage perso;
    if (!Personnage_Charger(&perso)) {
        while (!WindowShouldClose()) {
            BeginDrawing();
                ClearBackground(DARKGRAY);
                DrawText("Impossible de charger : " IMAGE, 20, 20, 24, RED);
                DrawText("Lance le programme depuis le dossier qui contient le dossier assets.", 20, 60, 20, RAYWHITE);
                DrawText(TextFormat("Dossier actuel : %s", GetWorkingDirectory()), 20, 100, 20, YELLOW);
            EndDrawing();
        }
        CloseWindow();
        return 1;
    }

    Sprite sprite = Sprite_Creer(&perso);
    bool lecture = true;

    while (!WindowShouldClose()) {
        Visionneuse(&perso, &sprite, &lecture);
    }

    Personnage_Decharger(&perso);
    CloseWindow();
    return 0;
}
