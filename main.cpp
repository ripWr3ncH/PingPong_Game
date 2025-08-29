#include<bits/stdc++.h>
#include<raylib.h>
#include "GameObjects.h"
#include "Ball.h"
#include "Global_vars.h"
#include "Racket.h"
#include "AI_Racket.h"
#include "MainMenu.h"

 const int screen_width = 1280;
 const int screen_height = 800;
 
using namespace std;



int main() {
   
    InitWindow(screen_width, screen_height, "Pong Mania");
    InitAudioDevice();

   

    Ball ball(screen_width / 2, screen_height / 2, 9, 9, 20);

    Racket Player;
    AI_Racket Com;
    Menu menu;
    GameObject* ptr = new Menu;
    ptr = &menu;
    //cin >> Player; //10,580,25,120,8
    //cin >> Com;    //1245,580,25,120,8
    Player.Set_Val(10, screen_height / 2 - 60, 25, 120, 8);
    Com.Set_Val(screen_width - 25 - 10, screen_height / 2 - 60, 25, 120, 8);

    
  

    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        
            BeginDrawing();

            ClearBackground(RAYWHITE);
            ptr->Draw();
            menu.Inputs(ball, Player, Com);

        
       
       
            EndDrawing();

        
    }

    CloseAudioDevice();
    CloseWindow();
    return 0;
}



