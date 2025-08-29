#include<bits/stdc++.h>
#include "Ball.h"
#include "Global_vars.h" 
#include<raylib.h>
using namespace std;



void Ball::Draw()
{
	DrawCircle(x, y, radius, Red);

}


void Ball::Update()
{
	x += speed_x;
	y += speed_y;
	Sound bounce = LoadSound("bounce.wav");


	if (y + radius >= GetScreenHeight() || y - radius <= 0)
	{
		speed_y *= -1;
		PlaySound(bounce);
	}

	if (x + radius >= GetScreenWidth())
	{
		 player_score++;

		reset_ball();

	}

	if (x - radius <= 0)
	{
		ai_score++;

		reset_ball();

	}

}

void Ball::reset_ball()
{
	x = GetScreenWidth() / 2;
	y = GetScreenHeight() / 2;



	int speed_choices[2] = { -1,1 };
	speed_x *= speed_choices[GetRandomValue(0, 1)];
	speed_y *= speed_choices[GetRandomValue(0, 1)];

}

float Ball::get_bally()
{
	return y;
}

float Ball::get_ballx() { return x; }

int Ball::get_rad() { return radius; }

