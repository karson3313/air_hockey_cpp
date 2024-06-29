#include "AHSingleController.h"

AHSingleController::AHSingleController(Stick &s_u, Stick &s_d, sf::Event &e) : stick_up(s_u), stick_down(s_d), event(e){
    std::fill(std::begin(keyPressed), std::end(keyPressed), false);
    stick_up_speed = 200.f;
}

void AHSingleController::singlePlay() {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Right)
            keyPressed[Right] = true;
        else if (event.key.code == sf::Keyboard::Left)
            keyPressed[Left] = true;
    }
    else if (event.type == sf::Event::KeyReleased) {
        if (event.key.code == sf::Keyboard::Right)
            keyPressed[Right] = false;
        else if (event.key.code == sf::Keyboard::Left)
            keyPressed[Left] = false;
    }
}

void AHSingleController::aiPlay(Puck &puck, sf::Time time) {
    if (puck.getPosition().x < stick_up.getBeginPosition().x)
        keyPressed[A] = true;
    else
        keyPressed[A] = false;
    if (puck.getPosition().x + 2 * puck.getSize() > stick_up.getEndPosition().x)
        keyPressed[D] = true;
    else
        keyPressed[D] = false;
}

void AHSingleController::singleMove(sf::Time time) {
    if (keyPressed[Right])
        stick_down.update(RIGHT, time);
    if (keyPressed[Left])
        stick_down.update(LEFT, time);
    if (keyPressed[D])
        stick_up.update(RIGHT, time);
    if (keyPressed[A])
        stick_up.update(LEFT, time);
}