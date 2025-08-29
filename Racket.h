#ifndef RACKET_H
#define RACKET_H

#include<bits/stdc++.h>
using namespace std;

class Racket
{


protected:
	void LimMove();

public:
	float x, y;
	int width, height, speed_y;
	Racket() {}
	void Set_Val(float x1, float y1, int w, int h, int sy);
	void Draw();
	void Update();
	friend ostream& operator << (ostream& out, Racket& c);
	friend istream& operator >> (istream& in, Racket& c);

	~Racket(){}
};
#endif