#include "AHMultiController.h"

AHMultiController::AHMultiController(Stick &s_u, Stick &s_d, sf::Event &e) : stick_up(s_u), stick_down(s_d), event(e){
    std::fill(std::begin(keyPressed), std::end(keyPressed), false);
}

void AHMultiController::multiPlay() {
    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Right)
            keyPressed[Right] = true;
        else if (event.key.code == sf::Keyboard::Left)
            keyPressed[Left] = true;
        else if (event.key.code == sf::Keyboard::D)
            keyPressed[D] = true;
        else if (event.key.code == sf::Keyboard::A)
            keyPressed[A] = true;
    }
    else if (event.type == sf::Event::KeyReleased) {
        if (event.key.code == sf::Keyboard::Right)
            keyPressed[Right] = false;
        else if (event.key.code == sf::Keyboard::Left)
            keyPressed[Left] = false;
        else if (event.key.code == sf::Keyboard::D)
            keyPressed[D] = false;
        else if (event.key.code == sf::Keyboard::A)
            keyPressed[A] = false;
    }
}

void AHMultiController::multiMove(sf::Time time) {
    if (keyPressed[Right])
        stick_down.update(RIGHT, time);
    if (keyPressed[Left])
        stick_down.update(LEFT, time);
    if (keyPressed[D])
        stick_up.update(RIGHT, time);
    if (keyPressed[A])
        stick_up.update(LEFT, time);
}
