#pragma once
#include "Point.h"
#include "Screen.h"
#include <iostream>

#define NUM_OF_KEYS 6

class Player {
private:
	int player_lvl = 0;
	int lives = 3;
	char keys[NUM_OF_KEYS];
	Screen& main_screen;
	Point position = Point(0, 0, 0, 0, '$');
	char inventory = ' ';

	// Spring Logic Members
	int spring_charges = 0; 
	char last_char = ' ';
	int spring_speed = 0;
	int spring_duration = 0;
	Direction spring_physics_dir = Direction::STAY;
	Direction lastDir = Direction::STAY;
	Direction spring_compression_dir = Direction::STAY;

public:
	Player(int lvl, Screen& _main_screen, char n_body = '$', const char _keys[NUM_OF_KEYS] = "wdxase")
		: main_screen(_main_screen)
	{
		lives = 3;
		player_lvl = lvl;
		position.set_body(n_body);
		memcpy(keys, _keys, NUM_OF_KEYS * sizeof(keys[0]));
	}

	// Getters
	Point get_position() const { return position; }
	char get_inventory() const { return inventory; }
	int get_charge();
	Direction get_lastDir() const;
	char getLastChar() const { return last_char; } // Added getter
	int getLives() const;
	char getStay() const //get the char for STAY direction
	{
		return keys[NUM_OF_KEYS - 2];
	}

	// Setters
	void set_position(int _x, int _y);
	void update_inventory(char n_inventory);
	void update_lvl(int n_lvl);
	void charge(int charge);
	void changeDirection(int direcrionIndex);
	void changeLivesBy(int add);
	
	// Spring Helpers
	void setSpringState(int speed, int duration, Direction dir);
	void applySpringPhysics(); // Helper to run physics one frame
	bool isUnderSpringEffect() const { return spring_duration > 0; }
	Direction getSpringDir() const { return spring_physics_dir; }
	int getSpringSpeed() const { return spring_speed; }
	int getSpringDuration() const { return spring_duration; }
	Direction getCompressionDir() const { return spring_compression_dir; }
	void setCompressionDir(Direction d) { spring_compression_dir = d; }
	void teleport(int x, int y);
	
	// Core Logic
	void move();
	Point discard_item(char item = ' ');
	Point handle_key_pressed(char key_pressed);

	// Checkers
	Point check_surroundings_return_point(char looking_for = ' ', int x_radius = 1, int y_radius = 1);
	bool check_surroundings(Point looking_for, int x_radius = 1, int y_radius = 1);
	bool check_surroundings(char looking_for, int x_radius = 1, int y_radius = 1);
	bool is_on(Point lever);
};