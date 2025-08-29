#include "AI_Racket.h"
#include <raylib.h>


void AI_Racket::Update(int ball_ypos)
{
	if(oppo_ch ==0){
	if (y + height / 2 > ball_ypos)
	{
		y = y - speed_y;
	}

	if (y + height/2 <= ball_ypos)
	{
		y = y + speed_y;

	}
	}
	else {

		if (IsKeyDown(KEY_UP))
		{
			y -= speed_y;
		}
		if (IsKeyDown(KEY_DOWN))
		{

			y += speed_y;
		}
	}
	LimMove();
}
