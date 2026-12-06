#include "raylib.h"
#include <math.h>


typedef struct { int n; Vector2 p[24]; } Sol;
static const Sol sols[] = {
    {22,{{16,108},{230,112},{350,155},{430,180},{510,177},
         {595,148},{1175,150},{1260,168},{1380,226},{1470,247},
         {1770,247},{1930,280},{2005,310},{2005,393},{1430,393},
         {1340,344},{1230,286},{1140,224},{615,224},{535,254},
         {390,252},{16,202}}},
    {17,{{20,330},{140,332},{315,395},{1190,400},{1270,373},
         {1380,330},{1480,300},{1995,300},{1995,480},{1900,524},
         {1450,539},{1270,510},{350,508},{210,458},{62,450},
         {20,417},{20,365}}}
};
static float clampf(float v,float a,float b) { return fminf(b,fmaxf(a,v)); }
static bool dansSol(Vector2 p, const Sol *s) {
    bool dedans=false;
    for(int i=0,j=s->n-1;i<s->n;j=i++) {
        Vector2 a=s->p[i],b=s->p[j];
        if((a.y>p.y)!=(b.y>p.y) &&
           p.x<(b.x-a.x)*(p.y-a.y)/(b.y-a.y)+a.x) dedans=!dedans;
    }
    return dedans;
}
static bool pointLibre(Vector2 p) {
    for(unsigned i=0;i<sizeof(sols)/sizeof(sols[0]);i++)
        if(dansSol(p,&sols[i])) return true;
    return false;
}
static bool libre(Vector2 p) {
    const float r=8;
    for(int i=0;i<8;i++) {
        float a=i*PI/4;
        if(!pointLibre((Vector2){p.x+cosf(a)*r,p.y+sinf(a)*r})) return false;
    }
    return pointLibre(p);
}
static float doux(float t) { t=clampf(t,0,1); return t*t*(3-2*t); }
static Vector2 lerpV(Vector2 a,Vector2 b,float t) {
    return (Vector2){a.x+(b.x-a.x)*t,a.y+(b.y-a.y)*t};
}
static void soldat(Vector2 p,float t,float sens) {
    float pas=sinf(t*9)*3;
    DrawEllipse((int)p.x,(int)p.y+11,12,4,Fade(BLACK,0.45f));
    DrawLineEx((Vector2){p.x-4,p.y+4},(Vector2){p.x-4+pas,p.y+11},4,DARKGRAY);
    DrawLineEx((Vector2){p.x+4,p.y+4},(Vector2){p.x+4-pas,p.y+11},4,DARKGRAY);
    DrawRectangle((int)p.x-7,(int)p.y-7,14,14,RAYWHITE);
    DrawRectangle((int)p.x-7,(int)p.y+3,14,3,DARKGRAY);
    DrawCircleV((Vector2){p.x,p.y-12},7,RAYWHITE);
    DrawRectangle((int)p.x-5,(int)p.y-14,10,3,BLACK);
    DrawLineEx((Vector2){p.x+sens*4,p.y-2},(Vector2){p.x+sens*17,p.y-2},4,BLACK);
}
static void decorAnime(float t) {
    const Vector2 voyants[]={{72,53},{220,101},{322,104},{552,103},{751,18},
        {826,18},{907,104},{1310,104},{1730,132},{630,247},{750,247},
        {830,247},{920,247},{1005,247},{1120,247},{70,476},{170,476},
        {903,573},{1390,635},{1470,635}};
    for(unsigned i=0;i<sizeof(voyants)/sizeof(voyants[0]);i++) {
        float v=0.4f+0.6f*(0.5f+0.5f*sinf(t*3+i*1.7f));
        Vector2 a=voyants[i];
        DrawCircleV(a,16,Fade(RED,0.07f*v));
        DrawRectangle((int)a.x-9,(int)a.y-2,18,3,Fade(RED,v));
    }
    const Vector2 bleus[]={{650,98},{433,320},{780,300},{1060,300}};
    for(int i=0;i<4;i++) {
        Vector2 a=bleus[i]; float v=0.65f+0.3f*sinf(t*2+i);
        DrawEllipse((int)a.x,(int)a.y+3,36,10,Fade(SKYBLUE,0.12f*v));
        DrawRectangle((int)a.x-22,(int)a.y-1,44,2,Fade(SKYBLUE,v));
    }
    const Vector2 vents[]={{464,37},{390,307},{400,607}};
    for(int j=0;j<3;j++) for(int i=0;i<12;i++) {
        float phase=fmodf(t*0.42f+i/12.0f+j*0.27f,1);
        Vector2 a={vents[j].x+sinf(i*2.1f+t)*phase*16,vents[j].y-phase*45};
        DrawCircleV(a,3+phase*12,Fade(LIGHTGRAY,(1-phase)*0.12f));
    }
    float a=sinf(t*0.24f),b=sinf(t*0.19f+2);
    soldat((Vector2){850+a*190,187},t,cosf(t*0.24f)>0?1:-1);
    soldat((Vector2){810+a*190,193},t+0.4f,cosf(t*0.24f)>0?1:-1);
    soldat((Vector2){800+b*310,450},t+1,cosf(t*0.19f+2)>0?1:-1);
    Vector2 d={1650+100*sinf(t*0.3f),440+25*cosf(t*0.3f)};
    DrawEllipse((int)d.x,(int)d.y+9,12,4,Fade(BLACK,0.5f));
    DrawRectangle((int)d.x-9,(int)d.y-8,18,16,GRAY);
    DrawCircleV((Vector2){d.x,d.y-8},9,DARKGRAY);
    DrawLineEx((Vector2){d.x,d.y-15},(Vector2){d.x,d.y-23},2,GRAY);
    DrawCircleV((Vector2){d.x+5*sinf(t*2),d.y-9},2,SKYBLUE);
    for(int i=0;i<12;i++) {
        float v=powf(0.5f+0.5f*sinf(t*3-i*0.7f),6);
        DrawRectangle(350+i*70,505,18,3,Fade(ORANGE,0.25f+v*0.7f));
    }
}
int main(void) {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(1280,720,"Hangar imperial");
    SetTargetFPS(60);
    const char *path="assets/hangar-imperial.png";
    if(!FileExists(path)) path=TextFormat("%sassets/hangar-imperial.png",GetApplicationDirectory());
    Texture2D map=LoadTexture(path);
    if(!map.id) { TraceLog(LOG_ERROR,"Image introuvable : assets/hangar-imperial.png"); CloseWindow(); return 1; }
    SetTextureFilter(map,TEXTURE_FILTER_BILINEAR);
    Vector2 joueur={100,160};
    Camera2D camera={0}; camera.zoom=1.25f; camera.target=joueur;
    bool ensemble=false, debug=false;
    float temps=0, intro=0, zoomJeu=1.25f;
    bool cinema=true;
    while(!WindowShouldClose()) {
        float dt=fminf(GetFrameTime(),0.05f);
        temps+=dt;
        if(IsKeyPressed(KEY_C)) { cinema=true; intro=0; }
        if(cinema) {
            intro+=dt;
            if(IsKeyPressed(KEY_ENTER) || intro>=11) { cinema=false; ensemble=false; }
        }
        if(!cinema && IsKeyPressed(KEY_TAB)) ensemble=!ensemble;
        if(IsKeyPressed(KEY_F1)) debug=!debug;
        if(IsKeyPressed(KEY_R)) joueur=(Vector2){100,160};
        float dx=(IsKeyDown(KEY_D)||IsKeyDown(KEY_RIGHT))-(IsKeyDown(KEY_A)||IsKeyDown(KEY_Q)||IsKeyDown(KEY_LEFT));
        float dy=(IsKeyDown(KEY_S)||IsKeyDown(KEY_DOWN))-(IsKeyDown(KEY_W)||IsKeyDown(KEY_Z)||IsKeyDown(KEY_UP));
        float len=sqrtf(dx*dx+dy*dy);
        if(!cinema && len>0) {
            float pas=(IsKeyDown(KEY_LEFT_SHIFT)?230:140)*dt/len;
            Vector2 p={joueur.x+dx*pas,joueur.y};
            if(libre(p)) joueur.x=p.x;
            p=(Vector2){joueur.x,joueur.y+dy*pas};
            if(libre(p)) joueur.y=p.y;
        }
        camera.offset=(Vector2){GetScreenWidth()/2.0f,GetScreenHeight()/2.0f+20};
        float vue=fminf(GetScreenWidth()/2100.0f,fmaxf(0.1f,(GetScreenHeight()-140)/682.0f));
        if(cinema) {
            if(intro<4) {
                camera.target=lerpV((Vector2){1810,270},(Vector2){1460,345},doux(intro/4));
                camera.zoom=1.3f;
            } else if(intro<8) {
                float f=doux((intro-4)/4);
                camera.target=lerpV((Vector2){1460,345},(Vector2){800,260},f);
                camera.zoom=1.3f+(vue-1.3f)*f;
            } else {
                float f=doux((intro-8)/3);
                camera.target=lerpV((Vector2){800,260},joueur,f);
                camera.zoom=vue+(zoomJeu-vue)*f;
            }
        } else if(ensemble) {
            camera.zoom=fminf(GetScreenWidth()/2100.0f,(GetScreenHeight()-100)/682.0f);
            camera.target=(Vector2){1024,341};
        } else {
            zoomJeu=clampf(zoomJeu+GetMouseWheelMove()*0.12f,0.65f,2.8f);
            camera.zoom=zoomJeu;
            camera.target.x+=(joueur.x-camera.target.x)*fminf(1,dt*8);
            camera.target.y+=(joueur.y-camera.target.y)*fminf(1,dt*8);
        }
        BeginDrawing(); ClearBackground((Color){4,8,18,255});
        BeginMode2D(camera);
        DrawTexture(map,0,0,WHITE);
        decorAnime(temps);
        if(debug) for(unsigned i=0;i<sizeof(sols)/sizeof(sols[0]);i++)
            for(int j=0;j<sols[i].n;j++)
                DrawLineEx(sols[i].p[j],sols[i].p[(j+1)%sols[i].n],2,GREEN);
        DrawCircleV(joueur,14,Fade(SKYBLUE,0.25f));
        DrawEllipse((int)joueur.x,(int)joueur.y+7,10,4,Fade(BLACK,0.6f));
        DrawCircleV(joueur,8,(Color){222,183,116,255});
        DrawCircleV((Vector2){joueur.x,joueur.y-4},5,RAYWHITE);
        DrawCircleLines((int)joueur.x,(int)joueur.y,11,SKYBLUE);
        DrawCircleLines(1800,345,24+3*sinf(temps*2),SKYBLUE);
        DrawText("ARRIVEE",1760,380,16,SKYBLUE);
        EndMode2D();
        DrawRectangle(0,0,GetScreenWidth(),54,Fade(BLACK,0.9f));
        DrawText("HANGAR IMPERIAL",22,16,24,RAYWHITE);
        DrawText(CheckCollisionPointCircle(joueur,(Vector2){1800,345},26)?"Zone d'arrivee atteinte !":"Objectif : rejoindre la plateforme a droite",22,GetScreenHeight()-60,20,SKYBLUE);
        DrawText("ZQSD / WASD / fleches : bouger | Maj : courir | Molette : zoom | Tab : carte | C : cinema | R : retour",22,GetScreenHeight()-30,16,LIGHTGRAY);
        if(cinema) {
            DrawRectangle(0,0,GetScreenWidth(),76,BLACK);
            DrawRectangle(0,GetScreenHeight()-100,GetScreenWidth(),100,BLACK);
            DrawText("HANGAR IMPERIAL",28,25,28,RAYWHITE);
            const char *texte=intro<4 ? "Secteur d'amarrage - patrouilles en activite" :
                intro<8 ? "Deux voies. Une plateforme a rejoindre." : "Infiltration - a vous de jouer.";
            DrawText(texte,28,GetScreenHeight()-78,22,SKYBLUE);
            DrawText("ENTREE : passer | C : rejouer la cinematique",28,GetScreenHeight()-40,18,LIGHTGRAY);
            if(intro<0.7f) DrawRectangle(0,0,GetScreenWidth(),GetScreenHeight(),Fade(BLACK,1-intro/0.7f));
        }
        EndDrawing();
    }
    UnloadTexture(map); CloseWindow(); return 0;
}
