#include "Player.h"
#include <cmath> 

void Player::set_position(int _x, int _y)
{
    position.set_cord(_x, _y);
}

void Player::changeLivesBy(int add)
{
    lives += add;
}

int Player::getLives() const
{
    return lives;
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
    // SPRING LOGIC: Handle automatic movement
    if (spring_duration > 0)
    {
        applySpringPhysics();
    }

    Point prev = position;
    char curr_screen_char;

    if (spring_duration > 0)
    {
         int physDirInt = (int)spring_physics_dir;
         Direction currentDir = lastDir;
         
         bool isOpposite = false;
         if (physDirInt != 4 && (int)currentDir != 4) {
             if (abs(physDirInt - (int)currentDir) == 2) isOpposite = true;
         }
         
         if (currentDir == Direction::STAY || isOpposite)
         {
             position.setDirection(Direction::STAY); 
         }
    }

    //move player (Normal Manual Movement)
    position.move();
    if (last_char != '!' && last_char != 'K' && last_char != 'B')
        prev.draw(last_char); // Correctly restore background
    else
        prev.draw(' ');

    last_char = main_screen.getCharAt(position);
    position.draw(); // Draw new

    //check if player is in valid place
    if (main_screen.isWall(position))
    {
        if (last_char == '*' && isUnderSpringEffect())
        {
            main_screen.changeCharAt(position, ' ');
        }
        else
        {
            position.draw(last_char);
            position = prev;
            position.draw();
            last_char = main_screen.getCharAt(prev); 
        }
    }
}

void Player::teleport(int x, int y)
{
    position.draw(last_char); // Erase from old pos
    set_position(x, y);
    last_char = main_screen.getCharAt(position); // Update for new pos
    position.draw(); // Draw at new pos
}

Point Player::discard_item(char item)
{
    Point temp = check_surroundings_return_point(); //this returns a point with ' ' check parameters default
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
        return temp; // Return the position where item was dropped
    }
    return Point(0, 0, 0, 0, ' '); // Return invalid point if nothing dropped
}

Point Player::handle_key_pressed(char key_pressed)
{
    int index = 0;

    if (std::tolower(key_pressed) == std::tolower(keys[NUM_OF_KEYS - 1])) {
        return discard_item(); // Return drop location check
    }

    for (char k : keys)
    {
        if (std::tolower(k) == std::tolower(key_pressed))
        {
            lastDir = (Direction)index;
            position.setDirection((Direction)index);
            break;
        }
        ++index;
    }
    return Point(0, 0, 0, 0, ' '); // No item dropped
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

void Player::setSpringState(int speed, int duration, Direction dir)
{
    spring_speed = speed;
    spring_duration = duration;
    spring_physics_dir = dir;
}

void Player::applySpringPhysics()
{
    if (spring_duration <= 0) return;

    // Move 'speed' times
    for (int i = 0; i < spring_speed; i++)
    {
        position.setDirection(spring_physics_dir);
        
        Point prev = position;
        position.move();
        
        // Collision logic
        if (main_screen.isWall(position))
        {
             char hitChar = main_screen.getCharAt(position);
             if (hitChar == '*')
             {
                 // Break obstacle and continue!
                 main_screen.changeCharAt(position, ' ');
             }
             else
             {
                // Hit wall, stop spring effect
                position = prev;
                spring_duration = 0;
                return; // Stop moving immediately
             }
        }
        
        // Visual update
        prev.draw(last_char); // Restore old char
        last_char = main_screen.getCharAt(position); // Update tracking for new pos
        position.draw();
    }
    
    // Decrement duration
    spring_duration--;
}