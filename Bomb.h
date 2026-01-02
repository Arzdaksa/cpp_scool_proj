#pragma once
#include "Point.h"
#include "Screen.h"

class Bomb {
	Point position;
	Screen& main_screen;
	int timer;

public:
	Bomb(Screen& _main_screen ,int x, int y) : main_screen(_main_screen),
		timer(10)
	{
		position = Point(x, y, 0, 0, 'B');
	};

	bool tick()
	{
		--timer;
		return timer == 0;
	}

	void draw()
	{
		position.draw();
		main_screen.changeCharAt(position, position.get_body());
	}

	Point getPosition()
	{
		return position;
	}

	bool operator=(Bomb b) const
	{
		return position == b.getPosition();
	}

	void set_body(char c)
	{
		position.set_body(c);
	}

	void set_cord(int _x, int _y)
	{
		position.set_cord(_x, _y);
	}

	char get_body()
	{
		return position.get_body();
	}
};