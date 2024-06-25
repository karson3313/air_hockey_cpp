#ifndef AIRHOCKEY_AHCONTROLLER_H
#define AIRHOCKEY_AHCONTROLLER_H
#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics.hpp>
#include <algorithm>
#include "Stick.h"

enum Key { Right, Left, D, A, KeyCount };

class AHController {
    Stick &stick_up;
    Stick &stick_down;
    sf::Event &event;
    bool keyPressed[KeyCount];
public:
    AHController(Stick &s_u, Stick &s_d,  sf::Event &e);
    void play();
    void move(sf::Time time);
};


#endif //AIRHOCKEY_AHCONTROLLER_H
