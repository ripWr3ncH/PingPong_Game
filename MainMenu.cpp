#include "MainMenu.h"
#include "Global_vars.h"
#include<bits/stdc++.h>
#pragma warning(disable : 4996)

extern const int screen_width = 1280;
extern const int screen_height = 800;


void Menu::Draw() {
    
    DrawText("Pong Mania", screen_width / 2 - 100, screen_height / 4.5, 45, BLACK);
    for (size_t i = 0; i < items.size(); i++) {
        if (i == selectedItem) {
            DrawText(items[i].c_str(), screen_width/2 -50, screen_height/3 + i * 40, 40, RED);
        }
        else {
            DrawText(items[i].c_str(), screen_width / 2 -50, screen_height / 3 + i * 40, 40, GREEN);
        }
    }
}


void Menu::Inputs(Ball ball, Racket Player, AI_Racket Com) {

    if (IsKeyPressed(KEY_UP)) {
        selectedItem = (selectedItem - 1 + items.size()) % items.size();
    }
    if (IsKeyPressed(KEY_DOWN)) {
        selectedItem = (selectedItem + 1) % items.size();
    }
    if (IsKeyPressed(KEY_ENTER)) {
        int p = 3;
        int play = 1;

        switch (selectedItem) {
        case 0:
            StartGame(ball, Player, Com);
            break;


        case 1:
            Opponent_menu();
            
            break;
        case 2:
            EndDrawing();
            CloseWindow();
            break;
        }
    }
}


template<typename T>
void cng_sp_direc(T& ob)
{
    ob.speed_x *= -1;
    
}


void Menu::StartGame(Ball ball, Racket Player, AI_Racket Com) {
    int p = 3;
    int play = 1;
    Menu m;
    bool isPaused = false;
    while (play) {
        BeginDrawing();
        if (IsKeyPressed(KEY_P)) {
            isPaused = !isPaused; // Toggle pause state
        }

        if (!isPaused) {

            ball.Update();
            Player.Update();
            Com.Update(ball.get_bally());

            Sound bounce = LoadSound("bounce.wav");

            if (CheckCollisionCircleRec(Vector2{ ball.get_ballx(), ball.get_bally() }, ball.get_rad(), Rectangle{ Player.x, Player.y, (float)Player.width, (float)Player.height })) {
                PlaySound(bounce);
                cng_sp_direc(ball);
            }
            if (CheckCollisionCircleRec(Vector2{ ball.get_ballx(), ball.get_bally() }, ball.get_rad(), Rectangle{ Com.x, Com.y, (float)Com.width, (float)Com.height })) {
                cng_sp_direc(ball);
                PlaySound(bounce);
            }

            ClearBackground(GREEN);
            DrawRectangle(0, 0, screen_width, screen_height, Green);
            DrawCircle(screen_width / 2, screen_height / 2, 120, light_Green);
            DrawLine(screen_width / 2, 0, screen_width / 2, screen_height, WHITE);

            ball.Draw();
            Player.Draw();
            Com.Draw();
            DrawText(TextFormat("%i", player_score), screen_width / 4 - 20, 20, 70, WHITE);
            DrawText(TextFormat("%i", ai_score), 3 * screen_width / 4 - 20, 20, 70, WHITE);

            time_t now = time(nullptr);
            tm* ptm = localtime(&now);
            char* ctime_str = asctime(ptm);

            fstream myfile;
            myfile.open("scores.txt", ios::app);



            if (player_score >= 5 || ai_score >= 5) {
                if (player_score >= 5)
                {
                    p = 9;

                }
                else
                {

                    p = 10;
                }
                myfile << " " << player_score << "\t" << ai_score << "\t" << ctime_str << endl;

            }

            if (p == 9 || p == 10) {
                ClearBackground(RAYWHITE);

                if (p == 9) {
                    if (oppo_ch == 0) {
                        DrawText("Game Over!!You WON!!", screen_width / 2 - 100, screen_height / 4, 40, BLACK);
                    }
                    else
                    {
                        DrawText("Game Over!!Left Player WON!", screen_width / 2 - 250, screen_height / 4, 40, BLACK);
                    }
                }
                else {
                    if (oppo_ch == 0) {
                        DrawText("Game Over!!You LOSE... :(", screen_width / 2 - 150, screen_height / 4, 40, BLACK);
                    }
                    else
                    {
                        DrawText("Game Over!!Right Player WON!", screen_width / 2 - 250, screen_height / 4, 40, BLACK);
                    }
                }

                myfile.close();
                DrawText("Press ENTER to Restart", screen_width / 2 - 150, screen_height / 2, 20, BLACK);
                player_score = 0;
                ai_score = 0;

                if (IsKeyPressed(KEY_ENTER)) {


                    play = 0;
                }
            }
        }
        else {
            ClearBackground(RAYWHITE);
            DrawText("Game Paused", screen_width / 2 - 100, screen_height / 4, 40, BLACK);
            DrawText("Press 'P' to Resume", screen_width / 2 - 200, screen_height / 2-100, 30, BLACK);
            DrawText("Press 'E' to goto main menu", screen_width / 2 - 200, screen_height / 2, 30, BLACK);
            DrawText("Press 'ESC' to Exit the Game", screen_width / 2 - 200, screen_height / 2+100, 30, BLACK);
            if (IsKeyDown(KEY_ESCAPE))
            {
                EndDrawing();
                CloseWindow();
            }
            if (IsKeyDown(KEY_E))
            {
                while (!WindowShouldClose()) {
                    BeginDrawing();

                    ClearBackground(RAYWHITE);
                    Draw();
                    Inputs(ball, Player, Com);

                    EndDrawing();
                }
            }

        }

   
        EndDrawing();
    }
}


void Menu::Opponent_menu()
{
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("Choose Your Opponent.", screen_width / 2 - 100, screen_height / 5, 35, BLACK);
        DrawText("Menu(Esc).", 10, screen_height / 10, 30, BLACK);

        for (size_t i = 0; i < opponent.size(); i++) {
            if (i == op_num) {
                DrawText(opponent[i].c_str(), screen_width / 2, screen_height / 3 + i * 40, 40, RED);
            }
            else {
                DrawText(opponent[i].c_str(), screen_width / 2, screen_height / 3 + i * 40, 40, GREEN);
            }
        }
        
        if (IsKeyPressed(KEY_UP)) {
            op_num = (op_num - 1 + opponent.size()) % opponent.size();
        }
        if (IsKeyPressed(KEY_DOWN)) {
            op_num = (op_num + 1) % opponent.size();
        }
        if (IsKeyPressed(KEY_ENTER))
        {
            
            switch (op_num)
            {
            case 0:
                
                oppo_ch = 0;

                break;
            case 1:
               
                oppo_ch = 1;
                break;

            }
            DrawRectangle(screen_width / 2, screen_height / 3 + op_num * 40, 120, 45, GREEN);
            
            
        }
       

        EndDrawing();
       
    }
 
}