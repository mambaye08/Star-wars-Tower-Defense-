#ifndef SPRITES_H
#define SPRITES_H

#include "raylib.h"
#include "unit.h"

// Images animees des unites

#define MAX_SPRITE_FRAMES 16
#define SPRITE_COUNT 9

typedef struct
{
    const char *path;                        // fichier image
    int colorKey;                            // fond a retirer : 0 aucun, 1 rose, 2 violet, 3 gris
    int facesRight;                          // 1 si le dessin regarde a droite
    int height;                              // hauteur a l'ecran en pixels
    int walkCount;                           // nombre d'images de marche
    Rectangle walk[MAX_SPRITE_FRAMES];       // images de marche
    int attackCount;                         // nombre d'images d'attaque
    Rectangle attack[MAX_SPRITE_FRAMES];     // images d'attaque
} SpriteInfo;

void loadSprites(void);
void unloadSprites(void);
void drawUnit(Unit u, int index, int side, Color fallback);   // index decale l'animation, fallback : couleur du rond si pas d'image

#endif
