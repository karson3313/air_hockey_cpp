#ifndef AIRHOCKEY_STICK_H
#define AIRHOCKEY_STICK_H
#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics.hpp>

class Stick {
    sf::Vector2i size;
    float speed;
    std::vector <sf::Vector2i> position;
    sf::Vector2i &screen_size;
public:
    Stick(sf::Vector2i &ssize);
};


#endif //AIRHOCKEY_STICK_H
