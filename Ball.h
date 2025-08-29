#ifndef BALL_H
#define BALL_H


using namespace std;

class Ball
{
	float x, y;
	int speed_x, speed_y;
	int radius;




public:
	Ball() {}
	Ball(float x1, float y1, int s_x, int s_y, int rad) :
		x{ x1 }, y{ y1 }, speed_x{ s_x }, speed_y{ s_y }, radius{ rad } {

	}

	void Draw();
	void Update();
	void reset_ball();
	float get_bally();
	float get_ballx();
	int get_rad();
	
	
	template<typename T>
	friend void cng_sp_direc(T&);
	
	~Ball(){}
};

#endif
