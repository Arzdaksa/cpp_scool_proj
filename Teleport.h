#pragma once
#include "Point.h"
#include "Player.h"

class Teleport {
	Point a;
	Point b;

public:
	Teleport(int a_x, int a_y, int b_x, int b_y) ///arz changed
	{
		a = Point(a_x, a_y, 0, 0, '<');
		b = Point(b_x, b_y, 0, 0, '<');
	}

	Point get_a()
	{
		return a;
	}

	Point get_b()
	{
		return b;
	}

	void tp_player(Player& pl);

};