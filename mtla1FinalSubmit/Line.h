#pragma once
#include "Point.h"
#include "Screen.h"

class Line {

	Point start;
	Screen& main_screen;
	int from_x, from_y;
	int to_x, to_y;

private:
	void reset();

public:
	Line (Screen& screen, int start_x, int start_y, int finish_x, int finish_y, char l_char) : main_screen(screen)
	{
		from_x = start_x;
		from_y = start_y;

		to_x = finish_x;
		to_y = finish_y;

		start = Point(start_x, start_y, 0, 0, l_char);
	}


	Point getStart_point() const
	{
		return start;
	}
	void print_line();
	void print_string_line(const char* p_str);
	void remove_line();
 };