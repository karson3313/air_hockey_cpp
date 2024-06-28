#ifndef AIRHOCKEY_STICK_H
#define AIRHOCKEY_STICK_H
#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics.hpp>

enum Direction {LEFT, RIGHT};

class Stick {
    sf::Vector2i size;
    float speed;
    sf::Vector2i &screen_size;
    sf::Vector2i &offset;
    sf::Vector2i pos_begin;
    sf::Vector2i pos_end;
public:
    Stick(sf::Vector2i &ssize, sf::Vector2i &ofs, sf::Vector2i beg);
    void update(Direction dir, sf::Time deltaTime);
    sf::Vector2i getBeginPosition();
    sf::Vector2i getEndPosition();
    sf::Vector2i getSize();
};


#endif //AIRHOCKEY_STICK_H
