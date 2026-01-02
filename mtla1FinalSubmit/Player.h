#pragma once
#include "Point.h"
#include "Screen.h"
#include <iostream>

#define NUM_OF_KEYS 6

class Player {
private:
	int player_lvl = 0;
	char keys[NUM_OF_KEYS];
	Screen& main_screen;
	Point position = Point(0, 0, 0, 0, '$');
	char inventory = ' ';

	// Spring Logic Members
	int spring_charges = 0;
	Direction lastDir = Direction::STAY;
	char last_char = ' ';

public:
	Player(int lvl, Screen& _main_screen, char n_body = '$', const char _keys[NUM_OF_KEYS] = "wdxase")
		: main_screen(_main_screen)
	{
		player_lvl = lvl;
		position.set_body(n_body);
		memcpy(keys, _keys, NUM_OF_KEYS * sizeof(keys[0]));
	}

	// Getters
	Point get_position() const { return position; }
	char get_inventory() const { return inventory; }
	int get_charge();
	Direction get_lastDir() const;


	// Setters
	void set_position(int _x, int _y);
	void update_inventory(char n_inventory);
	void update_lvl(int n_lvl);
	void charge(int charge);
	void changeDirection(int direcrionIndex);


	// Core Logic
	void move();
	void discard_item(char item = ' ');
	void handle_key_pressed(char key_pressed);

	// Checkers
	Point check_surroundings_return_point(char looking_for = ' ', int x_radius = 1, int y_radius = 1);
	bool check_surroundings(Point looking_for, int x_radius = 1, int y_radius = 1);
	bool check_surroundings(char looking_for, int x_radius = 1, int y_radius = 1);
	bool is_on(Point lever);
};