// Je reprends la visionneuse de Vador pour presenter le X-Wing manuellement.
#include "raylib.h"
#include <math.h>
#include <stdbool.h>
#include <stddef.h>
#define LARGEUR 1000
#define HAUTEUR 700
#define IMAGE "assets/x-wing.png"
#define ECHELLE 5.0f
#define NB_DIRS 5
#define NB_DIRS_ECRAN 8
#define MAX_TIRS 32

typedef enum {IDLE,MARCHE,ATTAQUE,SPECIAL_1,SPECIAL_2,MORT,DISPARITION,NB_ANIMS} NomAnim;
typedef struct {const char *nom;int nbParDir;float duree;bool boucle,ancrageHaut;} Animation;
typedef struct {Texture2D texture;Animation anims[NB_ANIMS];int nbAnims;float echelle;} Personnage;
typedef struct {
    const Personnage *perso;
    int anim,direction,frame;
    float temps;
    bool termine;
    unsigned emissions;
} Sprite;
typedef struct {Vector2 p,v;float vie;bool torpille;} Projectile;
static Projectile tirs[MAX_TIRS];
// Je garde les cinq poses de chaque orientation de la vraie planche.
static const Rectangle LIGNES[NB_DIRS]={
    {10,13,80,54},{11,85,87,64},{8,167,84,62},{11,247,87,66},{10,336,80,55}
};
static bool Personnage_Charger(Personnage *p){
    *p=(Personnage){0};p->echelle=ECHELLE;p->nbAnims=NB_ANIMS;
    const Animation liste[NB_ANIMS]={
        {"IDLE",1,.12f,true,false},
        {"MARCHE / VOL",5,.10f,true,false},
        {"ATTAQUE",5,.12f,false,false},
        {"SPECIAL_1 : SALVE",10,.09f,false,false},
        {"SPECIAL_2 : TORPILLES",10,.10f,false,false},
        {"MORT",10,.09f,false,false},
        {"DISPARITION",8,.08f,false,false}
    };
    for(int i=0;i<NB_ANIMS;i++)p->anims[i]=liste[i];
    const char *f=IMAGE;if(!FileExists(f))f=TextFormat("%s%s",GetApplicationDirectory(),IMAGE);
    p->texture=LoadTexture(f);
    if(!p->texture.id)return false;
    SetTextureFilter(p->texture,TEXTURE_FILTER_POINT);return true;
}
static Sprite Sprite_Creer(const Personnage *p){Sprite s={0};s.perso=p;return s;}
static void Sprite_Rejouer(Sprite *s){s->frame=0;s->temps=0;s->termine=false;s->emissions=0;}
static void Sprite_Jouer(Sprite *s,int animation){s->anim=animation;Sprite_Rejouer(s);}
static void Sprite_Direction(Sprite *s,int direction){s->direction=(direction%8+8)%8;}
static Vector2 Direction(int direction){float a=direction*PI/4;return (Vector2){-sinf(a),cosf(a)};}
static Rectangle FrameCourante(const Sprite *s,bool *miroir){
    int dir=s->direction;*miroir=dir>4;if(*miroir)dir=8-dir;
    Rectangle r=LIGNES[dir];
    // Je reutilise les poses de vol pour les effets qui n'ont pas leur propre ligne.
    int frame=(s->anim==IDLE||s->anim==MORT||s->anim==DISPARITION)?0:s->frame%5;
    r.x+=101*frame;return r;
}
static void Sprite_MettreAJour(Sprite *s,float dt){
    if(s->termine||dt<=0||!isfinite(dt))return;
    const Animation *a=&s->perso->anims[s->anim];s->temps+=dt;
    int frame=(int)(s->temps/a->duree);
    if(a->boucle)s->frame=frame%a->nbParDir;
    else{s->frame=frame<a->nbParDir?frame:a->nbParDir-1;s->termine=frame>=a->nbParDir;}
}
static Vector2 Centre(const Sprite *s,Vector2 pieds){
    bool miroir;Rectangle r=FrameCourante(s,&miroir);
    float h=r.height*s->perso->echelle;
    return (Vector2){pieds.x,pieds.y+(s->perso->anims[s->anim].ancrageHaut?h/2:-h/2)};
}
static void Sprite_Dessiner(const Sprite *s,Vector2 pieds,Color teinte){
    bool miroir;Rectangle src=FrameCourante(s,&miroir);
    float e=s->perso->echelle,w=src.width*e,h=src.height*e;
    Rectangle dest={pieds.x-w/2,s->perso->anims[s->anim].ancrageHaut?pieds.y:pieds.y-h,w,h};
    if(miroir)src.width=-src.width;
    if(s->anim==MORT)teinte=Fade(teinte,fmaxf(0,1-s->temps/.9f));
    if(s->anim==DISPARITION)teinte=Fade(teinte,fmaxf(0,.15f*(1-s->temps/.64f)));
    DrawTexturePro(s->perso->texture,src,dest,(Vector2){0,0},0,teinte);
}
static void Tirs_Effacer(void){for(int i=0;i<MAX_TIRS;i++)tirs[i].vie=0;}
static void Tir_Creer(const Sprite *s,Vector2 centre,bool torpille){
    Vector2 d=Direction(s->direction),cote={-d.y,d.x};float e=s->perso->echelle;
    for(int aile=-1;aile<=1;aile+=2)for(int i=0;i<MAX_TIRS;i++)if(tirs[i].vie<=0){
        float vitesse=torpille?320:600;
        tirs[i]=(Projectile){{centre.x+(d.x*18+cote.x*aile*18)*e,
                            centre.y+(d.y*18+cote.y*aile*18)*e},
                           {d.x*vitesse,d.y*vitesse},1.6f,torpille};break;
    }
}
// Je declenche les projectiles une fois par seuil, meme si une frame est lente.
static void Effets_Update(Sprite *s,Vector2 pieds,float dt){
    for(int i=0;i<MAX_TIRS;i++)if(tirs[i].vie>0){
        tirs[i].p.x+=tirs[i].v.x*dt;tirs[i].p.y+=tirs[i].v.y*dt;
        tirs[i].vie=fmaxf(0,tirs[i].vie-dt);
    }
    float seuils[4]={.18f,.36f,.54f,.72f};
    int nombre=s->anim==SPECIAL_1?4:(s->anim==ATTAQUE||s->anim==SPECIAL_2?1:0);
    for(int i=0;i<nombre;i++)if(!(s->emissions&(1u<<i))&&s->temps>=seuils[i]){
        Tir_Creer(s,Centre(s,pieds),s->anim==SPECIAL_2);s->emissions|=1u<<i;
    }
}
static void Effets_Dessiner(const Sprite *s,Vector2 pieds){
    for(int i=0;i<MAX_TIRS;i++)if(tirs[i].vie>0){
        Projectile *p=&tirs[i];float angle=atan2f(p->v.y,p->v.x)*180/PI+90;
        Rectangle src=p->torpille?(Rectangle){299,446,9,11}:(Rectangle){6,446,4,11};
        float e=s->perso->echelle*.55f,w=src.width*e,h=src.height*e;
        if(p->torpille)DrawCircleV(p->p,w*.55f,Fade(ORANGE,.25f));
        DrawTexturePro(s->perso->texture,src,(Rectangle){p->p.x,p->p.y,w,h},(Vector2){w/2,h/2},angle,WHITE);
    }
    Vector2 c=Centre(s,pieds);float e=s->perso->echelle;
    if(s->anim==MORT){
        // Je cree la destruction par effets, car la planche n'a pas de mort du vaisseau.
        float t=fminf(1,s->temps/.9f),opacite=sinf(t*PI);
        DrawCircleV(c,e*(4+t*8),Fade(ORANGE,opacite*.55f));
        DrawCircleV(c,e*(2+t*5),Fade(YELLOW,opacite*.7f));
        DrawCircleLines((int)c.x,(int)c.y,e*(4+t*25),Fade(ORANGE,opacite));
        for(int i=0;i<24;i++){
            float a=i*2.39996f,rayon=t*e*(12+i%7*3);
            Vector2 p={c.x+cosf(a)*rayon,c.y+sinf(a)*rayon*.7f};
            DrawRectangle((int)p.x,(int)p.y,2+i%3,2+i%3,Fade(i%2?ORANGE:GOLD,opacite));
        }
    }
    if(s->anim==SPECIAL_1||s->anim==SPECIAL_2){
        float duree=s->perso->anims[s->anim].nbParDir*s->perso->anims[s->anim].duree;
        float v=sinf(fminf(1,s->temps/duree)*PI);
        Vector2 d=Direction(s->direction);
        DrawCircleV((Vector2){c.x-d.x*12*e,c.y-d.y*12*e},e*4,Fade(SKYBLUE,v*.16f));
    }
}
static void Visionneuse(Personnage *perso,Sprite *sprite,bool *lecture){
    static bool enchaine=false;
    for(int i=0;i<perso->nbAnims;i++)if(IsKeyPressed(KEY_ONE+i)){
        enchaine=false;Sprite_Jouer(sprite,i);Tirs_Effacer();
    }
    Animation *a=&perso->anims[sprite->anim];
    if(IsKeyPressed(KEY_SPACE))*lecture=!*lecture;
    if(IsKeyPressed(KEY_TAB))a->ancrageHaut=!a->ancrageHaut;
    if(IsKeyPressed(KEY_R)){Sprite_Rejouer(sprite);Tirs_Effacer();}
    perso->echelle=fminf(8,fmaxf(1,perso->echelle+GetMouseWheelMove()*.5f));
    int dx=IsKeyDown(KEY_RIGHT)-IsKeyDown(KEY_LEFT),dy=IsKeyDown(KEY_DOWN)-IsKeyDown(KEY_UP);
    if(dx||dy)Sprite_Direction(sprite,(int)roundf(atan2f(-(float)dx,(float)dy)/(PI/4)));
    Vector2 pieds={LARGEUR/2.0f,560};
    if(*lecture){
        float dt=fminf(GetFrameTime(),.1f);
        Sprite_MettreAJour(sprite,dt);Effets_Update(sprite,pieds,dt);
        // Je reproduis l'enchainement mort/disparition de la visionneuse de Vador.
        if(sprite->termine){
            if(sprite->anim==MORT){enchaine=true;Sprite_Jouer(sprite,DISPARITION);}
            else if(sprite->anim==DISPARITION&&enchaine){enchaine=false;Sprite_Jouer(sprite,MORT);}
            else Sprite_Rejouer(sprite);
        }
    }
    bool miroir;Rectangle src=FrameCourante(sprite,&miroir);a=&perso->anims[sprite->anim];
    BeginDrawing();ClearBackground((Color){60,60,60,255});
    DrawLine(300,560,700,560,Fade(YELLOW,.5f));
    Sprite_Dessiner(sprite,pieds,WHITE);Effets_Dessiner(sprite,pieds);
    DrawText("Personnage : X-Wing",10,10,20,RAYWHITE);
    DrawText(TextFormat("Animation  : %s  (%s)",a->nom,a->boucle?"boucle":"une fois"),10,35,20,RAYWHITE);
    DrawText(TextFormat("Direction  : %d / 7 %s",sprite->direction,miroir?"(miroir)":""),10,60,20,RAYWHITE);
    DrawText(TextFormat("Frame      : %d / %d",sprite->frame,a->nbParDir-1),10,85,20,RAYWHITE);
    DrawText(TextFormat("Rectangle  : x=%d y=%d w=%d h=%d",(int)src.x,(int)src.y,(int)src.width,(int)src.height),10,110,20,YELLOW);
    DrawText(TextFormat("Lecture : %s (espace)   Ancrage : %s (tab)   Zoom : x%.1f (molette)",*lecture?"ON":"OFF",a->ancrageHaut?"haut":"bas",perso->echelle),10,135,20,RAYWHITE);
    for(int i=0;i<perso->nbAnims;i++)DrawText(TextFormat("%d  %s",i+1,perso->anims[i].nom),740,10+25*i,18,i==sprite->anim?YELLOW:RAYWHITE);
    DrawText("Fleches : direction | R : rejouer | Choisir avec 1 a 7",10,665,18,LIGHTGRAY);
    EndDrawing();
}
int main(void){
    InitWindow(LARGEUR,HAUTEUR,"X-Wing - Animations");SetTargetFPS(60);
    Personnage perso;
    if(!Personnage_Charger(&perso)){TraceLog(LOG_ERROR,"Image introuvable : " IMAGE);CloseWindow();return 1;}
    Sprite sprite=Sprite_Creer(&perso);bool lecture=true;
    while(!WindowShouldClose())Visionneuse(&perso,&sprite,&lecture);
    UnloadTexture(perso.texture);CloseWindow();return 0;
}
