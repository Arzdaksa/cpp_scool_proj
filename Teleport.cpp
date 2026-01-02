#include "Teleport.h"
#include "Point.h"

void Teleport::tp_player(Player& pl)
{
    Point p_position = pl.get_position();

    if (p_position.getX() == a.getX() && p_position.getY() == a.getY())
    {
        pl.teleport(b.getX() + 1, b.getY());
        pl.changeDirection(4);
    }
    else if (p_position.getX() == b.getX() && p_position.getY() == b.getY())
    {
        pl.teleport(a.getX() + 1, a.getY());
        pl.changeDirection(4);
    }

    a.draw(a.get_body());
    b.draw(b.get_body());
}
