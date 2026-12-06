
#include "raylib.h"
#include <math.h>
#include <stdlib.h>
#define IMAGE "assets/droide.png"

static const Rectangle VUES[]={{0,0,32,30},{0,64,32,30},{0,96,32,29},{0,32,32,30}};
static bool fondViolet(Color c){
    return c.r>95&&c.b>95&&(int)c.r-c.g>35&&(int)c.b-c.g>35&&abs((int)c.r-c.b)<45;
}
static Texture2D ChargerDroide(void){
    const char *f=IMAGE;
    if(!FileExists(f))f=TextFormat("%sassets/droide.png",GetApplicationDirectory());
    Image img=LoadImage(f);Texture2D texture={0};
    if(!img.data)return texture;
    Color *pixels=LoadImageColors(img);
    if(pixels){
        
        for(int i=0;i<img.width*img.height;i++)if(fondViolet(pixels[i]))pixels[i].a=0;
        Image propre={pixels,img.width,img.height,1,PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
        texture=LoadTextureFromImage(propre);UnloadImageColors(pixels);
    }
    UnloadImage(img);
    if(texture.id)SetTextureFilter(texture,TEXTURE_FILTER_POINT);
    return texture;
}
static float decalageMarche(float temps,float echelle){
    
    return sinf(temps*16)*echelle*.12f;
}
int main(void){
    InitWindow(1000,700,"Droide - Marche");SetTargetFPS(60);
    Texture2D texture=ChargerDroide();
    if(!texture.id){TraceLog(LOG_ERROR,"Image introuvable : " IMAGE);CloseWindow();return 1;}
    int direction=0;float temps=0,echelle=8;bool lecture=true;
    const char *noms[]={"Bas","Gauche","Haut","Droite"};
    while(!WindowShouldClose()){
        
        if(IsKeyDown(KEY_DOWN))direction=0;
        else if(IsKeyDown(KEY_LEFT))direction=1;
        else if(IsKeyDown(KEY_UP))direction=2;
        else if(IsKeyDown(KEY_RIGHT))direction=3;
        if(IsKeyPressed(KEY_SPACE))lecture=!lecture;
        if(IsKeyPressed(KEY_R))temps=0;
        echelle=fminf(16,fmaxf(1,echelle+GetMouseWheelMove()*.5f));
        if(lecture)temps+=fminf(GetFrameTime(),.1f);
        Rectangle src=VUES[direction];
        Rectangle dest={500-src.width*echelle/2,560-src.height*echelle+decalageMarche(temps,echelle),src.width*echelle,src.height*echelle};
        BeginDrawing();ClearBackground((Color){60,60,60,255});
        DrawLine(300,560,700,560,Fade(YELLOW,.5f));
        DrawTexturePro(texture,src,dest,(Vector2){0,0},0,WHITE);
        DrawText("Personnage : Droide ",10,10,20,RAYWHITE);
        DrawText("Animation : MARCHE",10,35,20,RAYWHITE);
        DrawText(TextFormat("Direction : %s",noms[direction]),10,60,20,RAYWHITE);
        DrawText(TextFormat("Lecture : %s | Zoom : x%.1f",lecture?"ON":"PAUSE",echelle),10,85,20,RAYWHITE);
        DrawText("Fleches : vue | Espace : pause | Molette : zoom | R : rejouer",10,665,18,LIGHTGRAY);
        EndDrawing();
    }
    
    UnloadTexture(texture);CloseWindow();return 0;
}
