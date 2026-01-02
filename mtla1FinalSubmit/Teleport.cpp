#include "Teleport.h"
#include "Point.h"

void Teleport::tp_player(Player& pl)
{
    Point p_position = pl.get_position();

    if (p_position.getX() == a.getX() && p_position.getY() == a.getY())
    {
        pl.set_position(b.getX() + 1, b.getY());
        pl.get_position().draw(pl.get_position().get_body());
        pl.handle_key_pressed(' '); //because none of the players use ' ' as a key, the player stays
    }
    else if (p_position.getX() == b.getX() && p_position.getY() == b.getY())
    {
        pl.set_position(a.getX() + 1, a.getY());
        pl.get_position().draw(pl.get_position().get_body());
        pl.handle_key_pressed(' '); //because none of the players use ' ' as a key, the player stays
    }

    a.draw(a.get_body());
    b.draw(b.get_body());
}
