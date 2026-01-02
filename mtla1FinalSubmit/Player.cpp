#include "Player.h"
#include <cmath> 

void Player::set_position(int _x, int _y)
{
    position.set_cord(_x, _y);
}

void Player::update_inventory(char n_inventory)
{
    if (n_inventory == ' ')
        inventory = n_inventory;

    if (inventory == ' ')
    {
        inventory = n_inventory;
    }
    else
    {
        position.draw(n_inventory);
    }
}

void Player::update_lvl(int n_lvl) {
    player_lvl = n_lvl;
}

void Player::charge(int charge)
{
    spring_charges = charge;
}

int Player::get_charge()
{
    return spring_charges;
}

void Player::changeDirection(int direcrionIndex)
{
    position.setDirection((Direction)direcrionIndex);
}

void Player::move() //arz changed
{
    Point prev = position;
    char curr_screen_char;

    //move player
    position.move();
    prev.draw(' ');
    curr_screen_char = main_screen.getCharAt(position);
    position.draw();

    //break obstacles if player is charged


    //check if player is in valid place
    if (main_screen.isWall(position))
    {
        if (curr_screen_char == '*' && spring_charges > 0)
        {
            main_screen.changeCharAt(position, ' ');
        }
        else
        {
            position.draw(curr_screen_char);
            position = prev;
            position.draw();
            prev.draw();
        }
    }
}

void Player::discard_item(char item)
{
    Point temp = check_surroundings_return_point(); //this returns a point with ' ' check params defult
    if (temp.getX() != 0 || temp.getY() != 0)
    {
        if (item != ' ')
        {
            temp.draw(item);
            main_screen.changeCharAt(temp, item);
        }
        else if (inventory != ' ')
        {
            temp.draw(inventory);
            main_screen.changeCharAt(temp, inventory);
            update_inventory(' ');
        }
    }

}

void Player::handle_key_pressed(char key_pressed)
{
    int index = 0;

    if (std::tolower(key_pressed) == std::tolower(keys[NUM_OF_KEYS - 1])) {
        discard_item();
        return;
    }

    Direction new_dir = Direction::STAY;

    for (char k : keys)
    {
        if (std::tolower(k) == std::tolower(key_pressed))
        {
            lastDir = (Direction)index;
            new_dir = (Direction)index;
            break;
        }
        ++index;
    }

    position.setDirection(new_dir);
}

Point Player::check_surroundings_return_point(char looking_for, int x_radius, int y_radius) 
{
    Point temp = Point(0, 0, 0, 0, looking_for);
    for (int _x = -x_radius; _x <= x_radius; _x++)
    {
        for (int _y = -y_radius; _y <= y_radius; _y++)
        {
            temp.set_cord(position.getX() + _x, position.getY() + _y);
            if (main_screen.getCharAt(temp) == looking_for)
            {
                return temp;
            }
        }
    }    
    Point noRes_point = Point(0, 0, 0, 0, ' ');

    return noRes_point;
}

Direction Player::get_lastDir() const
{
    return lastDir;
}

bool Player::check_surroundings(char looking_for, int x_radius, int y_radius)
{
	Point p = check_surroundings_return_point(looking_for, x_radius, y_radius);

    
	if (p.getX() != 0 || p.getY() != 0)
		return true;

	return false;
}

bool Player::check_surroundings(Point looking_for, int x_radius, int y_radius)
{
    int looking_x = looking_for.getX();
    int looking_y = looking_for.getY();

    for (int _x = -1* x_radius; _x <= x_radius; _x++)
    {
        for (int _y = -1 * y_radius; _y <= y_radius; _y++)
        {
            int n_x = position.getX() + _x;
            int n_y = position.getY() + _y;

            if (n_x == looking_x && n_y == looking_y)
                return true;
        }
    }

    return false;
}

bool Player::is_on(Point lever)
{
    return(position.getX() == lever.getX() && position.getY() == lever.getY());
}