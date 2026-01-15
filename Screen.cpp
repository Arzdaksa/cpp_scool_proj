#include "Screen.h"
#include <Windows.h>
#include <conio.h>

enum Keys { ESC = 27 };

void Screen::draw(int lvl_num) const {
	cls();
	gotoxy(0, 0);
	for (size_t i = 0; i < MAX_Y - 1; ++i) {
		cout << screen[lvl_num][i] << endl;
	}
	cout << screen[this->curr_lvl][MAX_Y - 1];
	cout.flush();
}

char Screen::show_menu() const
{
	draw(0);
	while (true)
	{
		if (_kbhit())
		{
			char key = _getch();
			return key;
		}
	}

	return 0;
}

char Screen::show_instructios() const
{
	draw(4);
	while (true)
	{
		if (_kbhit())
		{
			char key = _getch();
			if (key == ESC)
				break;

			if (std::toupper(key) == 'H')
			{
				return key;
			}
		}
	}

	return 0;
}

char Screen::show_pause() const
{
	draw(5);
	while (true)
	{
		if (_kbhit())
		{
			char key = _getch();
			if (key == ESC)
				break;

			if (std::toupper(key) == 'I')
			{
				key = show_instructios();
				draw(5);
			}

			if (std::toupper(key) == 'H')
			{
				return key;
			}
		}
	}

	return 0;
}

void Screen::initRiddles_fromFile()
{
	ifstream inFile("riddles.txt");

	if (!inFile) {
		cout << "Failed to open file: riddles.txt" << endl;
		return;
	}

	string line;
	int i = 0;
	while (i < RIDDLES && getline(inFile, line)) {
		riddles[i] = line;
		i++;
	}

	inFile.close();
}
