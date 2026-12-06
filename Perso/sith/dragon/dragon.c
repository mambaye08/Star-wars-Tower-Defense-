#include "raylib.h"

#include <math.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define LARGEUR        1000
#define HAUTEUR        700
#define IMAGE          "assets/dragon.png"
#define ECHELLE        2.5f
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
    int         lignes[3];
    int         nbLignes;
    bool        boucle;
    float       duree;
    int         gap;
} DefAnim;

static const DefAnim DEFS[] = {
    { "IDLE",        { 1, 2 },     2, true,  0.12f, 9 },
    { "MARCHE",      { 3, 4, 5 },  3, true,  0.07f, 9 },
    { "ATTAQUE",     { 6, 7 },     2, false, 0.09f, 9 },
    { "MORT",        { 8, 9, 10 }, 3, false, 0.09f, 9 },
    { "DISPARITION", { 11 },       1, false, 0.12f, 5 }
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

static int FramesDeBande(const Color *px, int w, Plage bande, int gap, bool *occCols, Rectangle *sortie, int maxSortie)
{
    ColonnesOccupees(px, w, bande, occCols);

    Plage plages[MAX_PLAGES];
    int n = Fusionner(occCols, w, gap, plages, MAX_PLAGES);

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

    Image img = LoadImage(IMAGE);
    if (img.data == NULL) {
        TraceLog(LOG_ERROR, "Image introuvable : %s", IMAGE);
        return false;
    }
    Color *px = LoadImageColors(img);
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
                total += FramesDeBande(px, w, bandes[idx], d->gap, occCols, tmp + total, MAX_FRAMES - total);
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

static bool FinAnim(const Sprite *s, const char *nom)
{
    return s->termine && s->anim == Personnage_ChercherAnim(s->perso, nom);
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

    DrawTexturePro(s->perso->texture, source, dest, (Vector2){ 0.0f, 0.0f }, 0.0f, teinte);
}

#define VITESSE          220.0f
#define MAX_PARTICULES   800

typedef enum {
    ETAT_IDLE,
    ETAT_MARCHE,
    ETAT_ATTAQUE,
    ETAT_MORT
} Etat;

typedef struct {
    Vector2 pos;
    Vector2 vel;
    float   gravite;
    float   vie;
    float   vieMax;
    float   taille;
    Color   couleur;
    bool    active;
} Particule;

typedef struct {
    Sprite  sprite;
    Vector2 pos;
    Etat    etat;
    int     frameVue;
    float   timerPoussiere;
    float   timerMort;
    bool    disparu;
} Joueur;

static const int DIR_CLAVIER[3][3] = {
    { 3, 4, 5 },
    { 2, 0, 6 },
    { 1, 0, 7 }
};

static const Vector2 VECTEUR_DIR[8] = {
    { 0.0f, 1.0f },
    { -0.7071f, 0.7071f },
    { -1.0f, 0.0f },
    { -0.7071f, -0.7071f },
    { 0.0f, -1.0f },
    { 0.7071f, -0.7071f },
    { 1.0f, 0.0f },
    { 0.7071f, 0.7071f }
};

static const char *NOMS_ETAT[] = { "IDLE", "MARCHE", "ATTAQUE", "MORT" };

static Particule particules[MAX_PARTICULES];
static float     tremblement = 0.0f;

static float Alea(float min, float max)
{
    return min + (max - min) * (float)GetRandomValue(0, 1000) / 1000.0f;
}

static void Secouer(float force)
{
    if (tremblement < force) tremblement = force;
}

static Vector2 Poitrine(Vector2 pieds)
{
    return (Vector2){ pieds.x, pieds.y - 130.0f };
}

static void Emettre(Vector2 pos, Vector2 vel, float gravite, float vie, float taille, Color couleur)
{
    for (int i = 0; i < MAX_PARTICULES; i++) {
        if (!particules[i].active) {
            particules[i].pos = pos;
            particules[i].vel = vel;
            particules[i].gravite = gravite;
            particules[i].vie = vie;
            particules[i].vieMax = vie;
            particules[i].taille = taille;
            particules[i].couleur = couleur;
            particules[i].active = true;
            return;
        }
    }
}

static void Etincelles(Vector2 centre, int nombre)
{
    for (int i = 0; i < nombre; i++) {
        float angle = Alea(0.0f, 6.2832f);
        float vitesse = Alea(120.0f, 380.0f);
        Color couleur = (GetRandomValue(0, 1) == 0) ? (Color){ 255, 80, 40, 255 } : (Color){ 255, 200, 80, 255 };
        Emettre(centre, (Vector2){ cosf(angle) * vitesse, sinf(angle) * vitesse },
                500.0f, Alea(0.4f, 0.8f), Alea(3.0f, 7.0f), couleur);
    }
}

static void Particules_MettreAJour(float dt)
{
    for (int i = 0; i < MAX_PARTICULES; i++) {
        Particule *p = &particules[i];
        if (!p->active) continue;
        p->vie -= dt;
        if (p->vie <= 0.0f) { p->active = false; continue; }
        p->vel.y += p->gravite * dt;
        p->pos.x += p->vel.x * dt;
        p->pos.y += p->vel.y * dt;
    }
}

static void Particules_Dessiner(void)
{
    for (int i = 0; i < MAX_PARTICULES; i++) {
        const Particule *p = &particules[i];
        if (!p->active) continue;
        float t = p->vie / p->vieMax;
        DrawCircleV(p->pos, p->taille * (0.4f + 0.6f * t), Fade(p->couleur, t));
    }
}

static void EffetAttaque(const Joueur *j, int f)
{
    Vector2 dir = VECTEUR_DIR[j->sprite.direction];
    Vector2 bouche = Poitrine(j->pos);
    bouche.x += dir.x * 90.0f;
    bouche.y += dir.y * 60.0f;

    if (f == 0) {
        for (int i = 0; i < 4; i++) {
            Emettre((Vector2){ bouche.x + Alea(-15.0f, 15.0f), bouche.y + Alea(-15.0f, 15.0f) },
                    (Vector2){ Alea(-20.0f, 20.0f), Alea(-60.0f, -20.0f) },
                    0.0f, Alea(0.3f, 0.5f), Alea(2.0f, 4.0f), (Color){ 255, 160, 40, 255 });
        }
    } else if (f == 1) {
        Etincelles(bouche, 16);
        Secouer(0.08f);
    } else if (f == 4) {
        Etincelles(bouche, 24);
        Secouer(0.12f);
    } else if (f == 7) {
        for (int i = 0; i < 10; i++) {
            Emettre((Vector2){ bouche.x + dir.x * 60.0f + Alea(-30.0f, 30.0f), bouche.y + Alea(-30.0f, 30.0f) },
                    (Vector2){ Alea(-25.0f, 25.0f), Alea(-80.0f, -30.0f) },
                    0.0f, Alea(0.6f, 1.0f), Alea(4.0f, 9.0f), (Color){ 150, 150, 150, 255 });
        }
    }
}
static Joueur Joueur_Creer(const Personnage *perso)
{
    Joueur j;
    memset(&j, 0, sizeof(j));
    j.sprite = Sprite_Creer(perso);
    j.pos = (Vector2){ LARGEUR / 2.0f, HAUTEUR - 60.0f };
    j.etat = ETAT_IDLE;
    j.frameVue = -1;
    Sprite_Jouer(&j.sprite, "IDLE");
    return j;
}

static void Joueur_MettreAJour(Joueur *j, float dt)
{
    int sx = 0;
    int sy = 0;
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) sx++;
    if (IsKeyDown(KEY_LEFT)  || IsKeyDown(KEY_A)) sx--;
    if (IsKeyDown(KEY_DOWN)  || IsKeyDown(KEY_S)) sy++;
    if (IsKeyDown(KEY_UP)    || IsKeyDown(KEY_W)) sy--;

    if (j->etat == ETAT_MORT) {
        if (IsKeyPressed(KEY_R)) {
            j->etat = ETAT_IDLE;
            j->disparu = false;
            j->timerMort = 0.0f;
            Sprite_Jouer(&j->sprite, "IDLE");
        } else if (FinAnim(&j->sprite, "MORT")) {
            j->timerMort += dt;
            if (j->timerMort >= 1.5f) Sprite_Jouer(&j->sprite, "DISPARITION");
        } else if (FinAnim(&j->sprite, "DISPARITION")) {
            j->disparu = true;
        }
    } else if (IsKeyPressed(KEY_E)) {
        j->etat = ETAT_MORT;
        j->disparu = false;
        j->timerMort = 0.0f;
        Sprite_Jouer(&j->sprite, "MORT");
    } else if (j->etat == ETAT_ATTAQUE) {
        if (j->sprite.termine) j->etat = ETAT_IDLE;
    } else if (IsKeyPressed(KEY_SPACE)) {
        j->etat = ETAT_ATTAQUE;
        j->frameVue = -1;
        Sprite_Jouer(&j->sprite, "ATTAQUE");
    }

    if (j->etat == ETAT_IDLE || j->etat == ETAT_MARCHE) {
        if (sx != 0 || sy != 0) {
            Sprite_Direction(&j->sprite, DIR_CLAVIER[sy + 1][sx + 1]);
            float k = (sx != 0 && sy != 0) ? 0.7071f : 1.0f;
            j->pos.x += sx * VITESSE * k * dt;
            j->pos.y += sy * VITESSE * k * dt;
            j->etat = ETAT_MARCHE;
            Sprite_Jouer(&j->sprite, "MARCHE");
        } else {
            j->etat = ETAT_IDLE;
            Sprite_Jouer(&j->sprite, "IDLE");
        }
    }

    if (j->pos.x < 80.0f)             j->pos.x = 80.0f;
    if (j->pos.x > LARGEUR - 80.0f)   j->pos.x = LARGEUR - 80.0f;
    if (j->pos.y < 300.0f)            j->pos.y = 300.0f;
    if (j->pos.y > HAUTEUR - 10.0f)   j->pos.y = HAUTEUR - 10.0f;

    Sprite_MettreAJour(&j->sprite, dt);

    if (j->etat == ETAT_MARCHE) {
        j->timerPoussiere += dt;
        if (j->timerPoussiere >= 0.06f) {
            j->timerPoussiere = 0.0f;
            for (int i = 0; i < 2; i++) {
                Emettre((Vector2){ j->pos.x + Alea(-20.0f, 20.0f), j->pos.y - Alea(0.0f, 8.0f) },
                        (Vector2){ Alea(-30.0f, 30.0f), Alea(-60.0f, -20.0f) },
                        0.0f, Alea(0.4f, 0.7f), Alea(5.0f, 10.0f), (Color){ 200, 190, 170, 255 });
            }
        }
    }

    if (j->etat == ETAT_ATTAQUE) {
        for (int f = j->frameVue + 1; f <= j->sprite.frame; f++) EffetAttaque(j, f);
    }
    j->frameVue = j->sprite.frame;

    if (j->etat == ETAT_ATTAQUE && !j->sprite.termine && j->sprite.frame >= 1 && j->sprite.frame <= 7) {
        Vector2 dir = VECTEUR_DIR[j->sprite.direction];
        Vector2 bouche = Poitrine(j->pos);
        for (int i = 0; i < 3; i++) {
            float dist = Alea(50.0f, 190.0f);
            Color feu = (GetRandomValue(0, 2) == 0) ? (Color){ 255, 230, 120, 255 } : (Color){ 255, 140, 40, 255 };
            Emettre((Vector2){ bouche.x + dir.x * dist + Alea(-8.0f, 8.0f), bouche.y + dir.y * dist * 0.6f + Alea(-8.0f, 8.0f) },
                    (Vector2){ dir.x * Alea(40.0f, 160.0f) + Alea(-30.0f, 30.0f), dir.y * Alea(40.0f, 120.0f) - Alea(20.0f, 80.0f) },
                    -60.0f, Alea(0.25f, 0.5f), Alea(3.0f, 8.0f), feu);
        }
    }

    if (tremblement > 0.0f) tremblement -= dt;
    Particules_MettreAJour(dt);
}

static void ModeJeu(Joueur *j)
{
    Joueur_MettreAJour(j, GetFrameTime());

    Camera2D cam = { 0 };
    cam.zoom = 1.0f;
    if (tremblement > 0.0f) {
        cam.offset = (Vector2){ Alea(-1.0f, 1.0f) * tremblement * 40.0f, Alea(-1.0f, 1.0f) * tremblement * 40.0f };
    }

    BeginDrawing();
        ClearBackground((Color){ 40, 44, 52, 255 });

        BeginMode2D(cam);
            for (int x = 0; x <= LARGEUR; x += 50) DrawLine(x, 0, x, HAUTEUR, Fade(WHITE, 0.05f));
            for (int y = 0; y <= HAUTEUR; y += 50) DrawLine(0, y, LARGEUR, y, Fade(WHITE, 0.05f));

            if (!j->disparu) Sprite_Dessiner(&j->sprite, j->pos, WHITE);

            Particules_Dessiner();
        EndMode2D();

        DrawText("Fleches / ZQSD : marcher    Espace : attaquer    E : mourir    R : se relever",
                 10, 10, 20, RAYWHITE);
        DrawText("Entree : visionneuse", 10, 35, 20, RAYWHITE);
        DrawText(TextFormat("Etat : %s   Direction : %d", NOMS_ETAT[j->etat], j->sprite.direction),
                 10, 60, 20, YELLOW);
        if (j->disparu) DrawText("R : revenir", LARGEUR / 2 - 60, HAUTEUR / 2, 24, YELLOW);
    EndDrawing();
}

static void Visionneuse(Personnage *perso, Sprite *sprite, bool *lecture)
{
    static bool enchaine = false;

    for (int i = 0; i < perso->nbAnims && i < 9; i++) {
        if (IsKeyPressed(KEY_ONE + i)) {
            enchaine = false;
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
        if (FinAnim(sprite, "MORT")) {
            enchaine = true;
            Sprite_Jouer(sprite, "DISPARITION");
        } else if (FinAnim(sprite, "DISPARITION") && enchaine) {
            enchaine = false;
            Sprite_Jouer(sprite, "MORT");
        } else if (sprite->termine) {
            Sprite_Rejouer(sprite);
        }
    }

    bool      miroir = false;
    Rectangle src = FrameCourante(sprite, &miroir);
    a = &perso->anims[sprite->anim];

    BeginDrawing();
        ClearBackground((Color){ 60, 60, 60, 255 });
        DrawLine(300, 560, 700, 560, Fade(YELLOW, 0.5f));
        Sprite_Dessiner(sprite, (Vector2){ LARGEUR / 2.0f, 560.0f }, WHITE);

        DrawText("Personnage : dragon trooper", 10, 10, 20, RAYWHITE);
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
    InitWindow(LARGEUR, HAUTEUR, "Visionneuse de personnages");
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
