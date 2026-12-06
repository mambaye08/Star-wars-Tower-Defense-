// Je conserve l'image originale de Tina et je construis le terrain en C.
// Je definis TINA_DANS_LE_JEU quand je veux utiliser le main de mon jeu.
#include "raylib.h"
#include <math.h>
#include <stddef.h>
#define TINA_LARGEUR 2100.0f
#define TINA_HAUTEUR 700.0f
#define TINA_INTRO 10.0f
#define TINA_NOMBRE_FLOCONS 220
static Texture2D tinaImage;
static float tinaTemps=0;
static const Color VIOLET_TINA={68,0,156,255};
static const Color NEIGE_TINA={252,252,252,255};
static const Color BLEU_TINA={0,112,236,255};
static const Color CYAN_TINA={32,200,248,255};
// Je garde le couloir libre et je reserve ces deux bandes pour les tours.
static const Rectangle tinaZonesTours[]={{170,235,1760,85},{170,465,1760,85}};
static const Rectangle tinaVoie={0,350,TINA_LARGEUR,80};
Vector2 Tina_Taille(void){return (Vector2){TINA_LARGEUR,TINA_HAUTEUR};}
int Tina_NombrePoints(void){return 2;}
Vector2 Tina_PointTrajet(int i){return (Vector2){i<=0?24:TINA_LARGEUR-24,390};}
int Tina_NombreZonesTours(void){return 2;}
Rectangle Tina_ZoneTours(int i){return tinaZonesTours[i<1?0:1];}
// Je verifie que la tour tient entierement dans une bande autorisee.
bool Tina_PosePossible(Vector2 position,float rayon){
    if(rayon<0)return false;
    for(int i=0;i<2;i++){
        Rectangle r=tinaZonesTours[i];
        if(position.x-rayon>=r.x&&position.x+rayon<=r.x+r.width&&
           position.y-rayon>=r.y&&position.y+rayon<=r.y+r.height)return true;
    }
    return false;
}
// Je charge la texture une fois et je garde ses pixels nets.
bool Tina_Charger(void){
    if(tinaImage.id)UnloadTexture(tinaImage);
    tinaImage=(Texture2D){0};
    const char *f="assets/tina-original.png";
    if(!FileExists(f))f=TextFormat("%sassets/tina-original.png",GetApplicationDirectory());
    tinaImage=LoadTexture(f);
    if(!tinaImage.id)return false;
    SetTextureFilter(tinaImage,TEXTURE_FILTER_POINT);
    tinaTemps=0;return true;
}
// Je fais avancer le temps des effets seulement quand la map n'est pas en pause.
void Tina_Update(float dt){if(dt>0&&isfinite(dt))tinaTemps+=fminf(dt,0.1f);}
// Je repete de petits morceaux de la planche pour former les bords de glace.
static void bordGlace(float y,bool falaise){
    Rectangle source=falaise?(Rectangle){160,70,32,32}:(Rectangle){160,58,32,12};
    float hauteur=falaise?64:24;
    for(int x=0;x<(int)TINA_LARGEUR;x+=64){
        float largeur=fminf(64,TINA_LARGEUR-x);
        Rectangle partie=source;partie.width*=largeur/64;
        DrawTexturePro(tinaImage,partie,(Rectangle){x,y,largeur,hauteur},(Vector2){0,0},0,WHITE);
    }
}
// Je place les figurants hors des zones de jeu : ils servent seulement au decor.
static Vector2 positionDroide(float t){return (Vector2){1050+760*sinf(t*.11f),580};}
static Vector2 positionTechnicien(float t){return (Vector2){1050+320*sinf(t*.075f),222};}
static void ambianceTina(void){
    // Je dessine le droide de maintenance qui roule sur la bordure basse.
    Vector2 d=positionDroide(tinaTemps);
    int x=(int)d.x,y=(int)d.y;
    DrawRectangle(x-9,y,18,3,Fade(BLEU_TINA,.35f));
    DrawRectangle(x-7,y-16,14,16,(Color){148,164,188,255});
    DrawRectangle(x-7,y-20,14,5,NEIGE_TINA);
    DrawRectangle(x-10,y-4,5,6,BLEU_TINA);
    DrawRectangle(x+5,y-4,5,6,BLEU_TINA);
    DrawRectangle(x-4,y-13,8,2,CYAN_TINA);
    DrawRectangle(x-2+(int)(sinf(tinaTemps*3)*3),y-17,3,2,RED);
    DrawRectangle(x-3,y-8,6,3,BLEU_TINA);
    // Je fais marcher le technicien sur la bordure haute, jamais sur la voie.
    Vector2 p=positionTechnicien(tinaTemps);
    x=(int)p.x;y=(int)p.y;
    int pas=(int)(sinf(tinaTemps*7)*2);
    DrawRectangle(x-4+pas,y-6,3,6,BLEU_TINA);
    DrawRectangle(x+2-pas,y-6,3,6,BLEU_TINA);
    DrawRectangle(x-5,y-17,11,12,(Color){164,184,220,255});
    DrawRectangle(x-4,y-24,9,8,NEIGE_TINA);
    DrawRectangle(x-2,y-22,5,3,(Color){28,36,95,255});
    DrawRectangle(x+5,y-14,4,6,(Color){100,112,148,255});
    // Je fais clignoter les balises entre la voie et les zones de tours.
    for(int i=0;i<8;i++){
        x=180+i*245;
        float phase=fmodf(tinaTemps*1.1f+i*.21f,1);
        Color c=phase<.22f?ORANGE:CYAN_TINA;
        for(int bord=0;bord<2;bord++){
            y=bord==0?338:458;
            DrawRectangle(x-3,y-2,7,3,BLEU_TINA);
            DrawRectangle(x,y-13,2,11,(Color){132,152,188,255});
            DrawRectangle(x-2,y-16,6,4,c);
            DrawRectangle(x-3,y-17,8,6,Fade(c,.12f));
        }
    }
    // Je fais sortir de la vapeur froide des conduits caches dans la falaise.
    for(int j=0;j<2;j++){
        Vector2 vent={j==0?460:1530,646};
        DrawRectangle((int)vent.x-11,(int)vent.y-4,22,8,(Color){60,72,112,255});
        for(int grille=0;grille<5;grille++)DrawRectangle((int)vent.x-8+grille*4,(int)vent.y-3,1,6,CYAN_TINA);
        for(int k=0;k<12;k++){
            float f=fmodf(tinaTemps*.25f+k/12.0f+j*.3f,1);
            int px=(int)(vent.x+f*35+sinf(k+tinaTemps)*f*7);
            int py=(int)(vent.y-f*48),taille=2+(int)(f*3)*2;
            DrawRectangle(px,py,taille,taille,Fade(WHITE,(1-f)*.13f));
        }
    }
    // Je fais tomber de petits eclats sous la falaise, hors de l'espace jouable.
    for(int i=0;i<8;i++){
        float f=fmodf(tinaTemps*.22f+i*.17f,1);
        if(f<.65f){
            x=120+i*260;y=641+(int)(f*f*100);
            DrawRectangle(x,y,2,3,Fade(CYAN_TINA,1-f));
        }
    }
    // Je dessine de legeres rafales sur les deux bords du sol enneige.
    float vent=fmaxf(0,sinf(tinaTemps*.35f));
    for(int i=0;i<12;i++){
        float px=fmodf(i*193.0f+tinaTemps*32,TINA_LARGEUR);
        y=i%2==0?210:558;
        DrawRectangle((int)px,y,36+i%3*12,2,Fade(CYAN_TINA,.035f*vent));
    }
}
// Je calcule la position de chaque flocon avec une vitesse propre a sa couche.
static Vector2 positionFlocon(int i,float temps){
    int couche=i%3;
    float vitesse=26+couche*17+i%7;
    float x=i*113.7f+temps*(10+couche*7)+sinf(temps*.7f+i)*10;
    float y=i*67.3f+temps*vitesse;
    // Je replace le flocon de l'autre cote quand il sort de la map.
    return (Vector2){fmodf(x+TINA_LARGEUR,TINA_LARGEUR),fmodf(y,TINA_HAUTEUR+8)-4};
}
static void neigeDessiner(void){
    for(int i=0;i<TINA_NOMBRE_FLOCONS;i++){
        Vector2 p=positionFlocon(i,tinaTemps);
        int taille=1+i%3;
        float opacite=.45f+(i%3)*.18f;
        // Je garde les flocons petits pour ne pas cacher les unites.
        // J'ajoute un bord bleu discret pour les voir aussi sur le sol blanc.
        DrawRectangle((int)p.x+1,(int)p.y+1,taille,taille,Fade(CYAN_TINA,opacite*.45f));
        DrawRectangle((int)p.x,(int)p.y,taille,taille,Fade(WHITE,opacite));
    }
}
// Je dessine la map dans la camera 2D, avant les unites de mon jeu.
void Tina_Dessiner(void){
    if(!tinaImage.id)return;
    DrawRectangle(0,0,(int)TINA_LARGEUR,(int)TINA_HAUTEUR,VIOLET_TINA);
    // Je place la planche d'origine comme paysage au-dessus du terrain.
    // Je masque seulement la petite interface a gauche dans le cadre affiche.
    Rectangle original={54,0,tinaImage.width-54,tinaImage.height};
    float hauteur=original.height*TINA_LARGEUR/original.width;
    DrawTexturePro(tinaImage,original,(Rectangle){0,76,TINA_LARGEUR,hauteur},(Vector2){0,0},0,WHITE);
    // J'agrandis le sol avec la meme couleur de neige que dans l'image.
    DrawRectangle(0,190,(int)TINA_LARGEUR,390,NEIGE_TINA);
    bordGlace(182,false);
    // Je trace une voie continue pour eviter les sauts du niveau de plateforme.
    DrawRectangle(0,(int)tinaVoie.y-6,(int)TINA_LARGEUR,6,BLEU_TINA);
    DrawRectangle(0,(int)tinaVoie.y,(int)TINA_LARGEUR,(int)tinaVoie.height,(Color){200,240,252,255});
    DrawRectangle(0,(int)(tinaVoie.y+tinaVoie.height),(int)TINA_LARGEUR,6,BLEU_TINA);
    for(int x=0;x<(int)TINA_LARGEUR;x+=32){
        DrawRectangle(x,348,16,2,CYAN_TINA);
        DrawRectangle(x+16,430,16,2,CYAN_TINA);
    }
    // Je garde les petits motifs de neige hors du passage et des zones de tours.
    for(int i=0;i<65;i++){
        int x=(i*137)%2100,y=i%2==0?218:564;
        DrawRectangle(x,y,4,2,CYAN_TINA);
    }
    bordGlace(575,false);bordGlace(599,true);
    ambianceTina();
    // Je fais scintiller la glace avec des carres pour garder le style retro.
    for(int i=0;i<30;i++){
        float phase=sinf(tinaTemps*1.6f+i*2.7f);
        if(phase>0.85f){
            int x=(i*173)%2100,y=i%2==0?195:590;
            DrawRectangle(x-2,y,5,1,Fade(WHITE,(phase-.85f)*6));
            DrawRectangle(x,y-2,1,5,Fade(WHITE,(phase-.85f)*6));
        }
    }
    neigeDessiner();
}
// Je libere la texture avant de fermer la fenetre.
void Tina_Liberer(void){if(tinaImage.id)UnloadTexture(tinaImage);tinaImage=(Texture2D){0};}
#ifndef TINA_DANS_LE_JEU
static float borner(float x,float a,float b){return fminf(b,fmaxf(a,x));}
static float doux(float x){x=borner(x,0,1);return x*x*(3-2*x);}
// Je lance cette presentation quand je compile ce fichier seul.
int main(void){
    InitWindow(1000,700,"Tina - Tower Defense");SetTargetFPS(60);
    if(!Tina_Charger()){TraceLog(LOG_ERROR,"Image introuvable : assets/tina-original.png");CloseWindow();return 1;}
    // Je prepare le temps de l'intro et le decalage de la camera.
    float intro=0,pan=0;bool pause=false,zones=false;
    Camera2D camera={0};camera.zoom=1;
    float maximum=TINA_LARGEUR-1000;
    while(!WindowShouldClose()){
        float dt=fminf(GetFrameTime(),.05f);
        // Je lis les touches de la camera, de la pause et du guide des tours.
        if(IsKeyPressed(KEY_R))intro=0;
        if(IsKeyPressed(KEY_SPACE))pause=!pause;
        if(IsKeyPressed(KEY_G))zones=!zones;
        if(!pause)Tina_Update(dt);
        // Je presente la map pendant l'intro, puis je laisse defiler la camera.
        if(intro<TINA_INTRO){
            intro=fminf(TINA_INTRO,intro+dt);
            if(intro<1)pan=0;
            else if(intro<7)pan=maximum*doux((intro-1)/6);
            else if(intro<8.5f)pan=maximum;
            else pan=maximum*(1-doux((intro-8.5f)/1.5f));
            if(IsKeyPressed(KEY_ENTER)){intro=TINA_INTRO;pan=0;}
        }else{
            if(IsKeyDown(KEY_RIGHT)||IsKeyDown(KEY_D))pan+=700*dt;
            if(IsKeyDown(KEY_LEFT)||IsKeyDown(KEY_A)||IsKeyDown(KEY_Q))pan-=700*dt;
            pan+=GetMouseWheelMove()*100;pan=borner(pan,0,maximum);
        }
        camera.target.x=pan;
        // Je dessine d'abord le decor, puis les indications a l'ecran.
        BeginDrawing();ClearBackground(VIOLET_TINA);
        BeginMode2D(camera);Tina_Dessiner();
        if(zones)for(int i=0;i<2;i++){
            DrawRectangleRec(tinaZonesTours[i],Fade(GREEN,.15f));
            DrawText("ZONE DE TOURS",(int)tinaZonesTours[i].x+10,(int)tinaZonesTours[i].y+10,18,BLEU_TINA);
        }
        EndMode2D();
        DrawRectangle(0,0,1000,44,Fade(BLACK,.86f));
        DrawText("TINA - IMAGE ORIGINALE",20,12,22,RAYWHITE);
        if(intro<TINA_INTRO){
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
    Tina_Liberer();CloseWindow();return 0;
}
#endif
