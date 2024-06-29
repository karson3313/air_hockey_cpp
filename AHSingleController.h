#ifndef AIRHOCKEY_AHSINGLECONTROLLER_H
#define AIRHOCKEY_AHSINGLECONTROLLER_H
#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics.hpp>
#include <algorithm>
#include "Stick.h"
#include "Puck.h"
#include "AHMultiController.h"

class AHSingleController {
    Stick &stick_up;
    Stick &stick_down;
    float stick_up_speed;
    sf::Event &event;
    bool keyPressed[KeyCount];
public:
    AHSingleController(Stick &s_u, Stick &s_d, sf::Event &e);
    void singlePlay();
    void aiPlay(Puck &puck, sf::Time time);
    void singleMove(sf::Time time);
};


#endif //AIRHOCKEY_AHSINGLECONTROLLER_H
