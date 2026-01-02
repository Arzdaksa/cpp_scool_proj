#pragma once
#include "Screen.h"
#include "Player.h"
#include "Point.h"
#include "Teleport.h"
#include "Lever.h"

#include <vector>
#include "Bomb.h"

class TheGame
{
	Screen main_screen;
	Player p1, p2;
	int game_level;
	std::vector<Bomb> activeBombs;
	
	void handleExplosion(Point center);


public:
	TheGame() : main_screen(),
		game_level(0),
		p1(game_level, main_screen, '$', "wdxase"),
		p2(game_level, main_screen, '&', "ilmjko") {}

	void init();
	void run();

private:
	bool game_engine();
	bool game_engine_lvl1();
	bool game_engine_lvl2();
	bool game_engine_lvl3();

	void spring_logic(Player& pl);
	void torchAndSum_logic(Player& p, Lever& lev, int& sum, int value, int leverS_index);

	void check_teleporter(Player& p);

	void printPlayers_data(Player& p1, Player& p2);
};
