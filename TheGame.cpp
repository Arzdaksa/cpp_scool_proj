#include "TheGame.h"
#include <conio.h>
#include <windows.h>
#include "Teleport.h"
#include "Line.h"
#include "Lever.h"
#include "Bomb.h"

#define TELE_NUMS 6 
#define LEVER_NUM 7
enum Keys { ESC = 27 };
int leversState[LEVER_NUM] = { 0,0,0,0,0,0,0 };
int level_done = 0;
static bool firstRun = true;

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
			main_screen.initScreen_fromFile();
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
			printPlayers_data(p1, p2);
			if (_kbhit()) {
				char key = _getch();
				if (key == Keys::ESC)
				{
					char key = main_screen.show_pause();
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
					Point d1 = p1.handle_key_pressed(key);
					Point d2 = p2.handle_key_pressed(key);
					

					if (d1.getX() != 0 && main_screen.getCharAt(d1) == 'B')
						activeBombs.push_back(Bomb(main_screen, d1.getX(), d1.getY()));

					if (d2.getX() != 0 && main_screen.getCharAt(d2) == 'B')
						activeBombs.push_back(Bomb(main_screen, d2.getX(), d2.getY()));
				}
			}
			
			// Handle Bombs
			for (size_t i = 0; i < activeBombs.size(); )
			{
				bool exploded = activeBombs[i].tick();
				if (exploded)
				{
					handleExplosion(activeBombs[i].getPosition());
					activeBombs.erase(activeBombs.begin() + i);
				}
				else
				{
					i++;
				}
			}

			p1.move();
			p2.move();
			
			// Collision Transfer Logic (Spring)
			if (p1.get_position() == p2.get_position())
			{
			    // Check if p1 hit p2
			    if (p1.isUnderSpringEffect())
			    {
			        p2.setSpringState(p1.getSpringSpeed(), p1.getSpringDuration(), p1.getSpringDir()); 
			    }
			    else if (p2.isUnderSpringEffect())
			    {
			        p1.setSpringState(p2.getSpringSpeed(), p2.getSpringDuration(), p2.getSpringDir());
			    }
			}
			Sleep(100); //players speed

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
		firstRun = true;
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
	static Lever leverArr[] = {
		Lever(main_screen, 6, 20),
		Lever(main_screen, 17, 20),
	};
	static Lever lv3 = Lever(main_screen, 3, 23);

	static Bomb bombArr[] = {
		Bomb(main_screen, 71,12),
		Bomb(main_screen, 71, 6),
		Bomb(main_screen, 49,21)
	};

	static Line doors[] = {
		Line(main_screen, 63, 6, 63, 7, '*'),
		Line(main_screen, 63, 11, 63, 12, '*'),
		Line(main_screen, 2, 17, 24, 17, '*')
	};

	static Point key = Point(6, 6, 0, 0, 'K');
	
	//print elements for first run of the level
	if (firstRun)
	{
		for (Bomb b : bombArr)
			b.draw();

		for (Line l : doors)
			l.print_line();

		key.draw();
		lv3.draw();

		firstRun = !firstRun;
	}
	
	Point p1Pos = p1.get_position();
	Point p2Pos = p2.get_position();

	if (p1Pos == leverArr[0].get_position())
	{
		leverArr[0].toggle();
		if (leverArr[0].check_state())
		{
			leverArr[1].set_state(false);
			doors[0].remove_line();
			doors[1].print_line();
		}
		else
		{
			doors[0].print_line();
		}
	}

	if (p1Pos == leverArr[1].get_position())
	{
		leverArr[1].toggle();
		if (leverArr[1].check_state())
		{
			leverArr[0].set_state(false);
			doors[1].remove_line();
			doors[0].print_line();
		}
		else
		{
			doors[1].print_line();
		}
	}
	
	if (p1Pos == lv3.get_position())
	{
		activeBombs.push_back(bombArr[2]);
		lv3.set_cord(0, 0);
		lv3.set_body('W');

		bombArr[2].set_body('W');
		bombArr[2].set_cord(0, 0);
	}

	for (Bomb b : bombArr)
	{
		if (p2Pos == b.getPosition())
		{
			if (p2.get_inventory() == ' ')
			{
				Point bombPos = b.getPosition();
				p2.update_inventory(b.get_body());
				bombPos.draw(' ');
				main_screen.changeCharAt(bombPos, ' ');
			}
			else if (p2.get_inventory() != 'B')
			{
				p2.discard_item('B');
			}
		}
	}

	if (p2Pos == key)
	{
		doors[2].remove_line();
	}


	for (Lever l : leverArr)
		l.draw();

	int p1x = p1.get_position().getX();
	int p1y = p1.get_position().getY();
	if (inRange(p1x, 28, 52) && p1y == 0)
	{
		int p2x = p2.get_position().getX();
		int p2y = p2.get_position().getY();
		if (inRange(p2x, 28, 52) && p2y == 0)
		{
			for (Lever l : leverArr)
				l.set_state(false);

			lv3.set_state(false);
			lv3.set_cord(3, 23);
			firstRun = true;

			return true;
		}
	}





	
	return false;
}

//Level 2 logic
bool TheGame::game_engine_lvl2()
{
	static int sum = 0;
	static int riddleToggler[2] = { 0 }; // 0:riddle didnt play, 1:playing ridddle, 2:riddle finished
	int xp1 = p1.get_position().getX();
	int yp1 = p1.get_position().getY();
	int xp2 = p2.get_position().getX();
	int yp2 = p2.get_position().getY();

	//create levers
	static Lever switch1(main_screen, 10, 15, leversState[0]);
	static Lever switch2(main_screen, 31, 15, leversState[1]);
	static Lever switch3(main_screen, 49, 15, leversState[2]);
	static Lever switch4(main_screen, 69, 15, leversState[3]);

	//create doors for easy printing and removing
	Line exitDoor = Line(main_screen, 32, 0, 46, 0, '2');
	static Line bigDoor1 = Line(main_screen, 17, 8, 62, 8, '*');
	static Line math_problem = Line(main_screen, 23, 3, 57, 7, ' ');

	//points for answer, answer2 made for answer >= 10 case
	static Point answer(40, 6, 0, 0, '0');
	static Point answer2(41, 6, 0, 0, ' ');

	//points for riddles
	static Point riddle1(13, 22, 0, 0, '?');
	static Point riddle2(60, 22, 0, 0, '?');


	//if the level is not finished and walls didnt print -> print doors
	if (!level_done && main_screen.getCharAt(exitDoor.getStart_point()) != '2')
	{
		exitDoor.print_line();
		bigDoor1.print_line();
	}

	//checks what char the players are on
	char p1Pos_char = main_screen.getCharAt(p1.get_position());
	char p2Pos_char = main_screen.getCharAt(p2.get_position());

	if (p1Pos_char == '!')
	{
		p1.update_inventory('!');
		Point tempP = p1.get_position();
		main_screen.changeCharAt(tempP, ' ');
	}
	else if (p1Pos_char == '?')
	{
		math_problem.print_string_line("2+3");
		riddleToggler[0] = 1;
	}

	if (p2Pos_char == '!')
	{
		p2.update_inventory('!');
		Point tempP = p2.get_position();
		main_screen.changeCharAt(tempP, ' ');
	}
	else if (p2Pos_char == '?')
	{
		math_problem.print_string_line("How many continents are there\non Earth?");
		riddleToggler[1] = 1;
	}

	int togglerSum = riddleToggler[0] + riddleToggler[1];
	if (togglerSum == 0)
	{
		riddle1.set_body('?');
		riddle2.set_body('?');
	}
	else if (togglerSum == 2)
	{
		if (riddleToggler[0] == 0)
			riddle1.set_body('?');
		else if (riddleToggler[1] == 0)
			riddle2.set_body('?');
	}
	else if (togglerSum == 1 || togglerSum == 4 || togglerSum == 3)
	{
		riddle1.set_body(' ');
		riddle2.set_body(' ');
	}

	riddle1.draw();
	riddle2.draw();
	main_screen.changeCharAt(riddle1, riddle1.get_body());
	main_screen.changeCharAt(riddle2, riddle2.get_body());


	//check if player is around lever
	torchAndSum_logic(p1, switch1, sum, 8, 0);
	torchAndSum_logic(p1, switch2, sum, 4, 1);
	torchAndSum_logic(p2, switch3, sum, 2, 2);
	torchAndSum_logic(p2, switch4, sum, 1, 3);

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

	//check if player finished riddle1
	if (sum == 5 && riddleToggler[0] == 1)
	{
		riddleToggler[0] = 2;
		sum = 0;
		if (switch1.check_state())
			switch1.toggle();
		if (switch2.check_state())
			switch2.toggle();
		if (switch3.check_state())
			switch3.toggle();
		if (switch4.check_state())
			switch4.toggle();
		math_problem.remove_line();
	}

	//check if player finished riddle2
	if (sum == 7 && riddleToggler[1] == 1)
	{
		riddleToggler[1] = 2;
		sum = 0;
		if (switch1.check_state())
			switch1.toggle();
		if (switch2.check_state())
			switch2.toggle();
		if (switch3.check_state())
			switch3.toggle();
		if (switch4.check_state())
			switch4.toggle();
		math_problem.remove_line();
	}

	//checks if level is finished
	if (!level_done && togglerSum == 4)
	{
		bigDoor1.remove_line();
		exitDoor.remove_line();
		math_problem.remove_line();
		answer.set_body(' ');
		answer2.set_body(' ');

		level_done = 1;
	}

	//check if level is finished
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

	// Check for spring via last_char because getCharAt returns player ($)
	if (p1.getLastChar() == '#')
	{
		spring_logic(p1);
	}

	if (p2.getLastChar() == '#')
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


void TheGame::spring_logic(Player& pl)
{	
	Point pos = pl.get_position();

	if (pl.getLastChar() == '#')
	{
		if (pl.get_charge() == 0)
		{
			pl.setCompressionDir(pl.get_lastDir());
		}
		
		pl.charge(pl.get_charge() + 1);
	}
	
	Direction inputDir = pl.get_lastDir();
	Direction compDir = pl.getCompressionDir();
	
	// Look ahead to see if we continue charging
	Point nextPos = pos;
	nextPos.setDirection(inputDir);
	nextPos.move();
	
	char nextChar = main_screen.getCharAt(nextPos);
	bool wallHit = main_screen.isWall(nextPos);
	bool stopPressed = (inputDir == Direction::STAY);
	bool deviation = (inputDir != compDir && inputDir != Direction::STAY);
	
	bool endOfSpring = (nextChar != '#');
	
	if (wallHit || stopPressed || deviation || endOfSpring)
	{
		int N = pl.get_charge();
		int speed = N;
		int duration = N * N;
		
		int releaseInt = (int)compDir; 
		int oppInt = (releaseInt + 2) % 4; // Simple inversion for 0-3 enum
		Direction releaseDir = (Direction)oppInt;
		
		// Safety check for enum range just in case
		if (releaseInt == 4) releaseDir = Direction::STAY; // Should not happen if charged
		
		pl.setSpringState(speed, duration, releaseDir);
		pl.charge(0); // Reset charge
	}
}

//teleporter logic function, gets the teleporter the player is on and teleports the player to destination
//used for level 3
void TheGame::check_teleporter(Player& p)
{
	Teleport teleporters[] = {
	Teleport(61, 6, 48, 20),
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

void TheGame::torchAndSum_logic(Player& p, Lever& lev, int& sum, int value, int leverS_index)
{
	if (p.check_surroundings(lev.get_position(), 7, 7))
	{
		if (p.get_inventory() == '!')
			lev.draw();

		if (p.get_position() == lev.get_position())
		{

			p.move();
			lev.toggle();
			if (lev.check_state())
			{
				sum += value;
			}
			else
			{
				sum -= value;
			}

			leversState[leverS_index] = lev.check_state();
			if (p.get_inventory() == '!')
				lev.draw();
		}
	}
	else
	{
		lev.get_position().draw(' ');
	}
}

void TheGame::printPlayers_data(Player& p1, Player& p2)
{
	Point p1_points[] = {
		Point(10, 2, 0, 0, p1.getLives() + '0'),
		Point(14, 3, 0, 0, p1.get_inventory())
	};

	Point p2_points[] = {
		Point(72, 2, 0, 0, p2.getLives() + '0'),
		Point(76, 3, 0, 0, p2.get_inventory())
	};

	for (int i = 0; i < 2; i++)
	{
		p1_points[i].draw();
		p2_points[i].draw();
	}
}

void TheGame::handleExplosion(Point center) {
    // 1. Remove the Bomb char itself
    main_screen.changeCharAt(center, ' ');
    center.draw(' ');

    // 2. Adjacent Walls (Diminish/Remove)
    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue;
            Point adj = center;
            adj.set_cord(center.getX() + dx, center.getY() + dy);
            char c = main_screen.getCharAt(adj);
            // "Diminished" -> We remove them as they are destroyed
            if (main_screen.isWall(adj) || c == 'W') {
                 main_screen.changeCharAt(adj, ' ');
                 adj.draw(' ');
            }
        }
    }

    // 3. Area Damage (Radius 3)
    for (int dx = -3; dx <= 3; dx++) {
        for (int dy = -2; dy <= 2; dy++) {
            Point target = center;
            target.set_cord(center.getX() + dx, center.getY() + dy);
            char c = main_screen.getCharAt(target);

            // Obstacles and Walls ('*' and 'W')
            if (c == '*' || c == 'W') {
                main_screen.changeCharAt(target, ' ');
                target.draw(' ');
            }

            // Players
            if (p1.get_position() == target) p1.changeLivesBy(-1);
            if (p2.get_position() == target) p2.changeLivesBy(-1);
        }
    }
}
