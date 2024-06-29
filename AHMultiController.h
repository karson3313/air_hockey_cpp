#ifndef AIRHOCKEY_AHMULTICONTROLLER_H
#define AIRHOCKEY_AHMULTICONTROLLER_H
#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics.hpp>
#include <algorithm>
#include "Stick.h"
#include "Puck.h"

enum Key { Right, Left, D, A, KeyCount };

class AHMultiController {
    Stick &stick_up;
    Stick &stick_down;
    sf::Event &event;
    bool keyPressed[KeyCount];
public:
    AHMultiController(Stick &s_u, Stick &s_d, sf::Event &e);
    void multiPlay();
    void multiMove(sf::Time time);
};


#endif //AIRHOCKEY_AHMULTICONTROLLER_H
