#ifndef AIRHOCKEY_PUCK_H
#define AIRHOCKEY_PUCK_H
#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics.hpp>


class Puck {
    int size;
    sf::Vector2f velocity;
    sf::Vector2i position;
    sf::Vector2i &screen_size;
    sf::Vector2i &offset;
public:
    Puck(sf::Vector2i &ssize, sf::Vector2i &ofs);
    int getSize() const;
};


#endif //AIRHOCKEY_PUCK_H
