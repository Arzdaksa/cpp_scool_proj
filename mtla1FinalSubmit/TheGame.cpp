#include "TheGame.h"
#include <conio.h>
#include <windows.h>
#include "Teleport.h"
#include "Line.h"
#include "Lever.h"

#define TELE_NUMS 6 
#define LEVER_NUM 7
enum Keys { ESC = 27 };
int leversState[LEVER_NUM] = { 0,0,0,0,0,0,0 };
int level_done = 0;

//Game starting point (main)
void TheGame::init()
{
	while (true)
	{
		char key = main_screen.show_menu();

		if (key == '1')
		{
			++game_level;
			run();
			game_level = 0;
		}
		else if (key == '2')
		{
			main_screen.show_instructios();
		}
		else if (key == '3')
		{
			break;
		}
	}
}

//Game running and level changing logic
void TheGame::run()
{
	while (game_level < main_screen.LEVELS)
	{
		if (game_level == 0 || game_level == 4)
			return;

		p1.update_lvl(game_level);
		p2.update_lvl(game_level);
		main_screen.update_curr_lvl(game_level); //arz added
		main_screen.draw(game_level);

		switch (game_level)
		{
		case (1):
			p1.set_position(12, 24);
			p2.set_position(63, 24);
			break;

		case (2):
			p1.set_position(12, 24);
			p2.set_position(63, 24);
			break;

		case (3):
			p1.set_position(76, 6);
			p2.set_position(76, 18);
			break;

		default:
			break;
		}

		while (true) {
			if (_kbhit()) {
				char key = _getch();
				if (key == Keys::ESC)
				{
					char key = main_screen.show_instructios();
					if (std::toupper(key) == 'H')
					{
						game_level = 0;
						break;
					}
					else
					{
						main_screen.draw(game_level);
					}
				}
				else {
					p1.handle_key_pressed(key);
					p2.handle_key_pressed(key);
				}
			}

			p1.move();
			p2.move();
			Sleep(200);

			bool res = game_engine();
			if (res)
			{
				game_level++;
				break;
			}
		}

		//reset global vars for next lever
		p1.update_inventory(' ');
		p2.update_inventory(' ');
		level_done = 0;
		for (int l = 0; l < LEVER_NUM; l++)
			leversState[l] = 0;

	}
}

//Function for activating eatch level logic
bool TheGame::game_engine()
{
	if (game_level == 1)
		return game_engine_lvl1();
	else if (game_level == 2)
		return game_engine_lvl2();
	else if (game_level == 3)
		return game_engine_lvl3();

	return false;
}

//Level 1 logic
bool TheGame::game_engine_lvl1()
{
	static Lever leversArr[] = {
		Lever(main_screen, 5, 22, leversState[0]),
		Lever(main_screen, 22, 18, leversState[1]),
		Lever(main_screen, 18, 12, leversState[2]),
		Lever(main_screen, 6, 6, leversState[3]),
		Lever(main_screen, 50, 6, leversState[4]),
		Lever(main_screen, 43, 11, leversState[5]),
		Lever(main_screen, 60, 6, leversState[6])
	};

	Line exitDoor = Line(main_screen, 29, 0, 56, 0, '1');
	if (!level_done && main_screen.getCharAt(exitDoor.getStart_point()) != '1')
		exitDoor.print_line();

	Point p1Pos = p1.get_position();
	Point p2Pos = p2.get_position();

	for (int leverIndex = 0; leverIndex < LEVER_NUM; leverIndex++)
	{
		Point leverPos = leversArr[leverIndex].get_position();
		if (p1.is_on(leverPos))
		{
			leversArr[leverIndex].toggle();
			leversState[leverIndex] = leversArr[leverIndex].check_state();
		}

		if (p2.is_on(leverPos))
		{
			leversArr[leverIndex].toggle();
			leversState[leverIndex] = leversArr[leverIndex].check_state();
		}

		leversArr[leverIndex].draw();
	}

	if (leversArr[4].check_state() && !level_done)
	{
		level_done = 1;
		exitDoor.remove_line();
	}


	if (level_done)
	{
		if ((inRange(p1Pos.getX(), 29, 56) && p1Pos.getY() == 0) || (inRange(p2Pos.getX(), 29, 56) && p2Pos.getY() == 0))
		{
			for (Lever l : leversArr)
			{
				if (l.check_state())
					l.toggle();
			}
			return true;
		}
	}
	return false;
}

//Level 2 logic
bool TheGame::game_engine_lvl2()
{
	static int sum = 0;
	int xp1 = p1.get_position().getX();
	int yp1 = p1.get_position().getY();
	int xp2 = p2.get_position().getX();
	int yp2 = p2.get_position().getY();

	//create levers
	static Lever switch1(main_screen, 11, 11, leversState[0]);
	static Lever switch2(main_screen, 26, 11, leversState[1]);
	static Lever switch3(main_screen, 46, 11, leversState[2]);
	static Lever switch4(main_screen, 60, 11, leversState[3]);

	//create doors for easy printing and removing
	Line exitDoor = Line(main_screen, 32, 0, 46, 0, '2');
	static Line bigDoor = Line(main_screen, 6, 9, 73, 9, '*');
	static Line math_problem = Line(main_screen, 25, 4, 56, 8, ' ');

	//points for answer, answer2 made for answer >= 10 case
	static Point answer(40, 6, 0, 0, '0');
	static Point answer2(41, 6, 0, 0, ' ');

	//if the level is not finished and walls didnt print -> print doors
	if (!level_done && main_screen.getCharAt(exitDoor.getStart_point()) != '2')
	{
		exitDoor.print_line();
		bigDoor.print_line();
		math_problem.print_string_line("   (100^0.5 + (2*3)^2 + 2*2)   \n/(81^0.5 - (9^0.5)^2 + 2*2 + 6)\n             =                 \n \n        HINT: BINARY");
	}

	//checks if player is over a torch
	Point p1Pos = p1.get_position();
	if (main_screen.getCharAt(p1Pos) == '!')
	{
		p1.update_inventory('!');
		main_screen.changeCharAt(p1Pos, ' ');
	}

	Point p2Pos = p2.get_position();
	if (main_screen.getCharAt(p2Pos) == '!')
	{
		p2.update_inventory('!');
		main_screen.changeCharAt(p2Pos, ' ');
	}

	//check if player is around lever
	if (p1.check_surroundings(switch1.get_position(), 5, 3))
	{
		if (p1.get_inventory() == '!')
			switch1.draw();

		//if player toggled a switch
		if (p1.is_on(switch1.get_position()))
		{
			p1.move();
			switch1.toggle();
			if (switch1.check_state()) //add sum if lever is on
			{
				sum += 8;
			}
			else
			{
				sum -= 8;
			}

			leversState[0] = switch1.check_state();

			if (p1.get_inventory() == '!')
				switch1.draw();
		}
	}
	else
	{
		switch1.get_position().draw(' ');
	}


	if (p1.check_surroundings(switch2.get_position(), 5, 3))
	{
		if (p1.get_inventory() == '!')
			switch2.draw();

		if (p1.is_on(switch2.get_position()))
		{

			p1.move();
			switch2.toggle();
			if (switch2.check_state())
			{
				sum += 4;
			}
			else
			{
				sum -= 4;
			}

			leversState[1] = switch2.check_state();
			if (p1.get_inventory() == '!')
				switch2.draw();
		}
	}
	else
	{
		switch2.get_position().draw(' ');
	}

	if (p2.check_surroundings(switch3.get_position(), 5, 3))
	{
		if (p2.get_inventory() == '!')
			switch3.draw();

		if (p2.is_on(switch3.get_position()))
		{

			p2.move();
			switch3.toggle();
			if (switch3.check_state())
			{
				sum += 2;
			}
			else
			{
				sum -= 2;
			}

			leversState[2] = switch3.check_state();
			if (p2.get_inventory() == '!')
				switch3.draw();
		}
	}
	else
	{
		switch3.get_position().draw(' ');
	}

	if (p2.check_surroundings(switch4.get_position(), 5, 3))
	{
		if (p2.get_inventory() == '!')
			switch4.draw();

		if (p2.is_on(switch4.get_position()))
		{

			p2.move();
			switch4.toggle();
			if (switch4.check_state())
			{
				sum += 1;
			}
			else
			{
				sum -= 1;
			}

			leversState[3] = switch4.check_state();
			if (p2.get_inventory() == '!')
				switch4.draw();
		}
	}
	else
	{
		switch4.get_position().draw(' ');
	}

	if (sum >= 10)
	{
		answer2.set_body((sum % 10) + '0');
		answer.set_body('1');
		answer.draw();
		answer2.draw();
	}
	else if (!level_done)
	{
		answer.set_body(sum + '0');
		answer2.set_body(' ');
		answer.draw();
		answer2.draw();
	}

	if (sum == 5)
	{
		if (!level_done)
		{
			bigDoor.remove_line();
			exitDoor.remove_line();
			math_problem.remove_line();
			answer.set_body(' ');
			answer2.set_body(' ');

			level_done = 1;
		}
	}

	if (yp1 == 0 && inRange(xp1, 32, 46) && inRange(xp2, 32, 46) && yp2 == 0)
	{
		//this is to reset level if player wawnt to play again
		sum = 0;
		if (switch1.check_state())
			switch1.toggle();
		if (switch2.check_state())
			switch2.toggle();
		if (switch3.check_state())
			switch3.toggle();
		if (switch4.check_state())
			switch4.toggle();

		Point torch = Point(20, 20, 0, 0, '!');
		main_screen.changeCharAt(torch, torch.get_body());
		torch.set_cord(56, 20);
		main_screen.changeCharAt(torch, torch.get_body());

		return true;
	}
	return false;
}

//arz added
bool TheGame::game_engine_lvl3()
{
	//level3 components
	Line exitDoor = Line(main_screen, 73, 10, 79, 14, '3');
	Line breakableDoor = Line(main_screen, 4, 14, 13, 14, '*');
	Line breakableObstacle1 = Line(main_screen, 14, 5, 18, 5, '*');
	Line breakableObstacle2 = Line(main_screen, 27, 8, 31, 8, '*');
	Line breakableObstacle3 = Line(main_screen, 41, 16, 45, 16, '*');

	Point key1 = Point(7, 10, 0, 0, 'K');
	Point key2 = Point(22, 18, 0, 0, 'K');

	//players position info
	char p1_pos_char = main_screen.getCharAt(p1.get_position());
	char p2_pos_char = main_screen.getCharAt(p2.get_position());
	int p1_x = p1.get_position().getX();
	int p1_y = p1.get_position().getY();
	int p2_x = p2.get_position().getX();
	int p2_y = p2.get_position().getY();

	//print all doors, springs and keys
	if (!level_done && main_screen.getCharAt(exitDoor.getStart_point()) != '3')
	{
		//print keys
		key1.draw();
		key2.draw();
		main_screen.changeCharAt(key1, key1.get_body());
		main_screen.changeCharAt(key2, key1.get_body());

		//print doors
		exitDoor.print_line();
		breakableDoor.print_line();
		breakableObstacle1.print_line();
		breakableObstacle2.print_line();
		breakableObstacle3.print_line();		
	}

	if (p1_pos_char == '#')
	{
		spring_logic(p1);
	}

	if (p2_pos_char == '#')
	{
		spring_logic(p2);
	}

	//teleport player 1
	if (p1_pos_char == '<')
		check_teleporter(p1);

	//teleport player 2
	if (p2_pos_char == '<')
		check_teleporter(p2);

	//player 1 taking key
	Point t_p1 = p1.get_position();
	if (p1_pos_char == 'K' && p1.get_inventory() == ' ')
	{
		p1.update_inventory('K');
		main_screen.changeCharAt(t_p1, ' ');
	}
	else if (p1_pos_char == 'K' && p1.get_inventory() == 'K')
	{
		p1.discard_item('K');
	}

	//player 2 taking key
	if (p2_pos_char == 'K' && p2.get_inventory() == ' ')
	{
		p2.update_inventory('K');
		Point t_p2 = p2.get_position();
		main_screen.changeCharAt(t_p2, ' ');
	}
	else if (p2_pos_char == 'K' && p2.get_inventory() == 'K')
	{
		p2.discard_item('K');
	}

	if (p1.get_inventory() == 'K' && p2.get_inventory() == 'K')
	{
		level_done = 1;
		p1.update_inventory(' ');
		p2.update_inventory(' ');

		//clear doors
		exitDoor.remove_line();
	}

	//end level
	if (inRange(p1_x, 75, 80) && inRange(p1_y, 10, 14))
		if (inRange(p2_x, 75, 80) && inRange(p2_y, 10, 14))
		{
			return true;
		}

	return false;
}

//spring logic function used to count charges and to launch player
void TheGame::spring_logic(Player& pl)
{
	char playerChar = main_screen.getCharAt(pl.get_position());
	Point pos = pl.get_position();
	main_screen.changeCharAt(pos, ' ');
	Point nextSpring = pl.check_surroundings_return_point('#', 2, 2);

	if (nextSpring.getX() != 0 || nextSpring.getY() != 0)
	{
		pl.charge(pl.get_charge() + 1);
	}
	else
	{
		int charges = pl.get_charge();
		Direction last = pl.get_lastDir();
		if (last == Direction::DOWN)
			pl.changeDirection(0);
		else if (last == Direction::LEFT)
			pl.changeDirection(1);
		else if (last == Direction::RIGHT)
			pl.changeDirection(3);
		else if (last == Direction::UP)
			pl.changeDirection(2);

		int firstLoop_flag = 1;
		while (charges > 0)
		{
			Point temp_pos = pl.get_position();
			for (int i = 0; i <= pl.get_charge(); i++)
			{
				temp_pos = pl.get_position();
				if (_kbhit())
				{
					char d = _getch();
					pl.handle_key_pressed(d);
				}

				pl.move();
				if (i <= pl.get_charge() && firstLoop_flag)
				{
					main_screen.changeCharAt(temp_pos, '#');
					temp_pos.draw('#');
				}
			}
			pl.move();
			firstLoop_flag = 0;
			--charges;
		}
		pl.charge(0);
	}
}

//teleporter logic function, gets the teleporter the player is on and teleports the player to destination
//used for level 3
void TheGame::check_teleporter(Player& p)
{
	Teleport teleporters[] = {
	Teleport(61, 4, 48, 20),
	Teleport(61, 20, 34, 12),
	Teleport(61, 12, 48, 4),
	Teleport(34, 4, 5, 19),
	Teleport(34, 20, 20, 12),
	Teleport(61, 8, 61, 16)
	};

	int i;
	for (i = 0; i < TELE_NUMS; i++)
	{
		teleporters[i].tp_player(p);
	}
}


