#include "Racket.h"
#include <raylib.h>
#include<bits/stdc++.h>

void Racket::LimMove()
{
	if (y <= 0)
	{
		y = 0;
	}
	if (y + height >= GetScreenHeight())
	{
		y = GetScreenHeight() - height;
	}
}

void Racket::Set_Val(float x1, float y1, int w, int h, int sy)
{
	x = x1; y = y1; width = w; height = h; speed_y = sy;
}

void Racket::Draw()
{
	DrawRectangle(x, y, width, height, WHITE);
}

void Racket::Update()
{
	if (IsKeyDown(KEY_W))
	{
		y -= speed_y;
	}
	if (IsKeyDown(KEY_S))
	{
		y += speed_y;
	}
	LimMove();

}

istream& operator >> (istream& in, Racket& c)
{
	in >> c.x >> c.y >> c.width >> c.height >> c.speed_y;
	return in;
}
ostream& operator<<(ostream& out, Racket& c)
{
	out << c.x << c.y << endl;
	return out;
}