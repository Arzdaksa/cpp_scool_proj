#pragma once
#include "Point.h"
#include "Screen.h"

class Lever 
{
	Point location;
	Screen main_screen;
	bool state;


public:
	Lever(Screen& _main_screen, int _x, int _y, bool _state = 0) : main_screen(_main_screen)
	{
		state = _state;
		location = Point(_x, _y, 0, 0, '\\');
		if (_state)
			toggle();

	}

	Point get_position() const
	{
		return location;
	}

	void toggle()
	{
		state = !state;
		if (state)
			location.set_body('/');
		else
			location.set_body('\\');
	}

	bool check_state() const
	{
		return state;
	}

	void draw()
	{
		location.draw();
		main_screen.changeCharAt(location, location.get_body());
	}

};