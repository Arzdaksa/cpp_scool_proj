#pragma once
#include <iostream>
#include "utils.h"

enum class Direction {
	UP,
	RIGHT,
	DOWN,
	LEFT,
	STAY
};

class Point {
	int x = 1, y = 1;
	int diff_x = 1, diff_y = 0;
	char ch = '*';

public:
	Point() {}
	Point(int x1, int y1, int diffx, int diffy, char c) {
		x = x1;
		y = y1;
		diff_x = diffx;
		diff_y = diffy;
		ch = c;
	}

	bool operator==(const Point& other) const
	{
		return (x == other.getX() && y == other.getY());
	}

	void draw() {
		draw(ch);
	}
	void draw(char c) {
		gotoxy(x, y);
		std::cout << c;
	}

	void set_cord(int _x, int _y)
	{
		x = _x;
		y = _y;
	}

	void set_body(char _ch)
	{
		ch = _ch;
	}

	void move();
	void setDirection(Direction dir);

	int getX() const {
		return x;
	}

	int getY() const {
		return y;
	}

	char get_body()
	{
		return ch;
	}

};

