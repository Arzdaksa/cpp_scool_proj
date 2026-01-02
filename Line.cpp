#include "Line.h"
#include "Point.h"
#include "Screen.h"
#include <Windows.h>

void Line::print_line()
{
	int diff_x = abs(to_x - start.getX());
	int diff_y = abs(to_y - start.getY());

	for (int i = 0; i <= diff_x; i++)
	{
		for (int j = 0; j <= diff_y; j++)
		{
			start.draw();
			main_screen.changeCharAt(start, start.get_body());
			start.set_cord(from_x + i, from_y + j);
		}
	}
	start.draw();
	main_screen.changeCharAt(start, start.get_body());

	reset();
}

void Line::print_string_line(const char* p_str)
{
	int index_main = 0;
	int index_x = 0;
	int index_y = 0;

	while (p_str[index_main] != '\0')
	{
		char currCh = p_str[index_main];
		start.set_cord(from_x + index_x, from_y + index_y);

		while (main_screen.isWall(start) || currCh == '\n')
		{
			++index_y;
			index_x = 0;
			++index_main;
			start.set_cord(from_x + index_x, from_y + index_y);
			currCh = p_str[index_main];
		}

		main_screen.changeCharAt(start, currCh);
		start.draw(currCh);

		++index_x;
		++index_main;
	}
	reset();
}

void Line::remove_line()
{
	int diff_x = abs(start.getX() - to_x);
	int diff_y = abs(start.getY() - to_y); 		

	for (int j = 0; j <= diff_y; j++)
	{
		for (int i = 0; i <= diff_x; i++)
		{
			start.draw(' ');
			main_screen.changeCharAt(start, ' ');
			start.set_cord(from_x + i, from_y + j);
			//Sleep(30);
		}
	}
	start.draw(' ');
	main_screen.changeCharAt(start, ' ');

	reset();
}

void Line::reset()
{
	start.set_cord(from_x, from_y);
}