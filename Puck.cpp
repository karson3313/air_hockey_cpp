#include "Puck.h"
 Puck::Puck(sf::Vector2i &ssize, sf::Vector2i &ofs) : screen_size(ssize), offset(ofs) {
    velocity = {2,2};
    position = {screen_size.x/2, screen_size.y/2};
    size = 20;
}

int Puck::getSize() const {
    return size;
}