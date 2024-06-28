#ifndef AIRHOCKEY_AHMANAGER_H
#define AIRHOCKEY_AHMANAGER_H
#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics.hpp>
#include "Puck.h"
#include "Stick.h"
#include "Puck.h"
#include "AHController.h"


class AHManager {
    sf::Vector2i screen_size;
    sf::Vector2i offset;
    sf::RenderWindow &window;
    sf::RectangleShape st;
    sf::Texture start;
public:
    explicit AHManager(sf::RenderWindow& win);
    void startGame();
    void multiplayerMode();
    void singleMode();
};


#endif //AIRHOCKEY_AHMANAGER_H
