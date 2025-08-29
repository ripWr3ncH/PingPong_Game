#ifndef MENUE_H
#define MENUE_H
#include <bits/stdc++.h>
#include "GameObjects.h"
#include "Ball.h"
#include "Racket.h"
#include "AI_Racket.h"
#include <raylib.h>
#include <ctime>
#include "Global_vars.h"
#include "Ball.h"

using namespace std;


class Menu : public GameObject
{
public:
    int selectedItem;
    vector<string> items;
    vector<string> opponent;
    int op_num;

    Menu() : selectedItem(0),op_num(0) {
        items.push_back("Start Game");
        items.push_back("Options");
        items.push_back("Exit");
        opponent.push_back("AI");
        opponent.push_back("Other");
    }

    void Draw();

   void Inputs(Ball ball, Racket Player, AI_Racket Com);
   
    void StartGame(Ball ball, Racket Player, AI_Racket Com);
    
    void Opponent_menu();
    ~Menu(){}
};
#endif