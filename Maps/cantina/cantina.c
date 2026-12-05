#include "raylib.h"
#include <math.h>
#include <stddef.h>
#define CANTINA_LARGEUR 4200.0f
#define CANTINA_HAUTEUR 700.0f
#define CANTINA_INTRO 10.0f
static Texture2D cantinaImage;
static float cantinaTemps=0;
static const Color FOND_CANTINA={35,29,18,255};
static const Color OR_CANTINA={180,146,65,255};

static const Rectangle cantinaZonesTours[]={{190,270,3820,80},{190,510,3820,80}};
static const Rectangle cantinaVoie={0,390,CANTINA_LARGEUR,90};
Vector2 Cantina_Taille(void){return (Vector2){CANTINA_LARGEUR,CANTINA_HAUTEUR};}
int Cantina_NombrePoints(void){return 2;}
Vector2 Cantina_PointTrajet(int i){return (Vector2){i<=0?24:CANTINA_LARGEUR-24,435};}
int Cantina_NombreZonesTours(void){return 2;}
Rectangle Cantina_ZoneTours(int i){return cantinaZonesTours[i<1?0:1];}
bool Cantina_PosePossible(Vector2 position,float rayon){
    if(rayon<0)return false;
    for(int i=0;i<2;i++){
        Rectangle r=cantinaZonesTours[i];
        if(position.x-rayon>=r.x&&position.x+rayon<=r.x+r.width&&
           position.y-rayon>=r.y&&position.y+rayon<=r.y+r.height)return true;
    }
    return false;
}
bool Cantina_Charger(void){
    if(cantinaImage.id)UnloadTexture(cantinaImage);
    cantinaImage=(Texture2D){0};
    const char *f="assets/cantina-original.png";
    if(!FileExists(f))f=TextFormat("%sassets/cantina-original.png",GetApplicationDirectory());
    cantinaImage=LoadTexture(f);
    if(!cantinaImage.id)return false;
    SetTextureFilter(cantinaImage,TEXTURE_FILTER_POINT);
    cantinaTemps=0;return true;
}
void Cantina_Update(float dt){if(dt>0&&isfinite(dt))cantinaTemps+=fminf(dt,0.1f);}

static Vector2 pointDecor(float x,float y){
    float e=CANTINA_LARGEUR/2040;
    return (Vector2){(x-4)*e,(y-5)*e};
}

static void vieCantina(void){
    
    float x=2100+1600*sinf(cantinaTemps*.09f);
    float y=245;
    DrawEllipse((int)x,(int)y+3,10,3,Fade(BLACK,.4f));
    DrawRectangle((int)x-7,(int)y-20,14,20,(Color){142,149,137,255});
    DrawRectangle((int)x-7,(int)y-24,14,5,GRAY);
    DrawRectangle((int)x-10,(int)y-3,5,6,DARKGRAY);
    DrawRectangle((int)x+5,(int)y-3,5,6,DARKGRAY);
    DrawRectangle((int)x-3,(int)y-17,6,3,SKYBLUE);
    DrawRectangle((int)x-5,(int)y-10,10,2,DARKGRAY);
    DrawLineEx((Vector2){x,y-24},(Vector2){x,y-30},1,GRAY);
  
    const Vector2 boissons[]={{91,66},{354,66},{1410,66}};
    for(int j=0;j<3;j++)for(int i=0;i<7;i++){
        Vector2 p=pointDecor(boissons[j].x,boissons[j].y);
        float f=fmodf(cantinaTemps*.23f+i/7.0f+j*.19f,1);
        p.x+=sinf(cantinaTemps+i)*f*9;p.y-=f*35;
        DrawRectangle((int)p.x,(int)p.y,2+(int)(f*5),2+(int)(f*4),Fade(LIGHTGRAY,(1-f)*.09f));
    }
    
    Vector2 holo=pointDecor(1011,72);
    float v=.55f+.15f*sinf(cantinaTemps*13);
    DrawEllipse((int)holo.x,(int)holo.y,11,3,Fade(SKYBLUE,.4f));
    DrawRectangle((int)holo.x-5,(int)holo.y-22,10,18,Fade(SKYBLUE,v*.35f));
    for(int i=0;i<5;i++){
        float ligne=fmodf(cantinaTemps*12+i*4,20);
        DrawRectangle((int)holo.x-5,(int)(holo.y-2-ligne),10,1,Fade(SKYBLUE,v*.6f));
    }
}
void Cantina_Dessiner(void){
    if(!cantinaImage.id)return;
    DrawRectangle(0,0,(int)CANTINA_LARGEUR,(int)CANTINA_HAUTEUR,FOND_CANTINA);
    Rectangle decor={4,5,2040,110};
    float e=CANTINA_LARGEUR/decor.width;
    float hautDecor=decor.height*e;
    DrawTexturePro(cantinaImage,decor,(Rectangle){0,0,CANTINA_LARGEUR,hautDecor},(Vector2){0,0},0,WHITE);
    
    Rectangle sol={4,87,2040,27};float hauteurBande=sol.height*e;
    for(float y=hautDecor;y<660;y+=hauteurBande){
        float h=fminf(hauteurBande,660-y);
        Rectangle partie=sol;partie.height*=h/hauteurBande;
        DrawTexturePro(cantinaImage,partie,(Rectangle){0,y,CANTINA_LARGEUR,h},(Vector2){0,0},0,WHITE);
    }
    DrawRectangle(0,(int)cantinaVoie.y,(int)CANTINA_LARGEUR,(int)cantinaVoie.height,Fade((Color){128,110,56,255},.16f));
    DrawRectangle(0,(int)cantinaVoie.y-2,(int)CANTINA_LARGEUR,2,Fade(OR_CANTINA,.30f));
    DrawRectangle(0,(int)(cantinaVoie.y+cantinaVoie.height),(int)CANTINA_LARGEUR,2,Fade(OR_CANTINA,.30f));
    DrawRectangle(0,660,(int)CANTINA_LARGEUR,40,(Color){25,22,15,255});
    vieCantina();
    const Vector2 consoles[]={{26,46},{531,56},{1196,57},{2036,44}};
    for(int i=0;i<4;i++){
        Vector2 p=pointDecor(consoles[i].x,consoles[i].y);
        float v=.35f+.5f*(.5f+.5f*sinf(cantinaTemps*2.7f+i*1.7f));
        DrawRectangle((int)p.x-2,(int)p.y-3,3,2,Fade(ORANGE,v));
        DrawRectangle((int)p.x+1,(int)p.y,3,2,Fade(SKYBLUE,v));
    }
    const Vector2 alcoves[]={{91,53},{222,53},{354,53},{484,53},{617,53},{1280,53},{1410,53}};
    for(int i=0;i<7;i++){
        Vector2 p=pointDecor(alcoves[i].x,alcoves[i].y);
        DrawRectangle((int)p.x-42,(int)p.y-16,84,38,Fade(ORANGE,.014f+.008f*sinf(cantinaTemps*1.2f+i)));
    }
    for(int i=0;i<65;i++){
        float x=fmodf(i*139.3f+cantinaTemps*(3+i%3),CANTINA_LARGEUR);
        float y=40+fmodf(i*47.7f+cantinaTemps*(2+i%4),165);
        DrawRectangle((int)x,(int)y,1,1,Fade(GOLD,.15f+.10f*sinf(cantinaTemps+i)));
    }
}
void Cantina_Liberer(void){
    if(cantinaImage.id)UnloadTexture(cantinaImage);
    cantinaImage=(Texture2D){0};
}
#ifndef CANTINA_DANS_LE_JEU
static float borner(float x,float a,float b){return fminf(b,fmaxf(a,x));}
static float doux(float x){x=borner(x,0,1);return x*x*(3-2*x);}
int main(void){
    InitWindow(1000,700,"Cantina - Tower Defense");SetTargetFPS(60);
    if(!Cantina_Charger()){TraceLog(LOG_ERROR,"Image introuvable : assets/cantina-original.png");CloseWindow();return 1;}
    float intro=0,pan=0;bool pause=false,zones=false;
    Camera2D camera={0};camera.zoom=1;
    float maximum=CANTINA_LARGEUR-1000;
    while(!WindowShouldClose()){
        float dt=fminf(GetFrameTime(),.05f);
        if(IsKeyPressed(KEY_R))intro=0;
        if(IsKeyPressed(KEY_SPACE))pause=!pause;
        if(IsKeyPressed(KEY_G))zones=!zones;
        if(!pause)Cantina_Update(dt);
        if(intro<CANTINA_INTRO){
            intro=fminf(CANTINA_INTRO,intro+dt);
            if(intro<1)pan=0;
            else if(intro<7)pan=maximum*doux((intro-1)/6);
            else if(intro<8.5f)pan=maximum;
            else pan=maximum*(1-doux((intro-8.5f)/1.5f));
            if(IsKeyPressed(KEY_ENTER)){intro=CANTINA_INTRO;pan=0;}
        }else{
            if(IsKeyDown(KEY_RIGHT)||IsKeyDown(KEY_D))pan+=700*dt;
            if(IsKeyDown(KEY_LEFT)||IsKeyDown(KEY_A)||IsKeyDown(KEY_Q))pan-=700*dt;
            pan+=GetMouseWheelMove()*100;pan=borner(pan,0,maximum);
        }
        camera.target.x=pan;
        BeginDrawing();ClearBackground(FOND_CANTINA);
        BeginMode2D(camera);Cantina_Dessiner();
        if(zones)for(int i=0;i<2;i++){
            DrawRectangleRec(cantinaZonesTours[i],Fade(GREEN,.15f));
            DrawText("ZONE DE TOURS",(int)cantinaZonesTours[i].x+10,(int)cantinaZonesTours[i].y+10,18,OR_CANTINA);
        }
        EndMode2D();
        DrawRectangle(0,0,1000,44,Fade(BLACK,.86f));
        DrawText("CANTINA",20,12,22,RAYWHITE);
        if(intro<CANTINA_INTRO){
            DrawRectangle(0,642,1000,58,BLACK);
            DrawText("Entree : passer l'introduction",25,663,18,RAYWHITE);
        }else{
            DrawText("Fleches : camera | R : intro | G : zones | Espace : pause",350,16,16,RAYWHITE);
            DrawRectangle(0,670,1000,30,Fade(BLACK,.7f));
            DrawText("Entree ennemie a gauche",18,677,16,LIGHTGRAY);
            DrawText("Zone de defense a droite",750,677,16,LIGHTGRAY);
        }
        EndDrawing();
    }
    Cantina_Liberer();CloseWindow();return 0;
}
#endif
