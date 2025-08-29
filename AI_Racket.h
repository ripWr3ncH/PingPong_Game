#pragma once
#include "Racket.h"
#include "Global_vars.h"
using namespace std;

class AI_Racket : public Racket
{
public:
	AI_Racket(){}
	void Update(int ball_ypos);
	friend ostream& operator << (ostream& out, Racket& c);
	friend istream& operator >> (istream& in, Racket& c);

	~AI_Racket(){}
};