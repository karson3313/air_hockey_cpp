#include <iostream>
#include <SFML/Graphics.hpp>
#include "AHManager.h"

int main() {
    sf::Vector2i screen_size {600, 800};
    sf::RenderWindow window(sf::VideoMode(screen_size.x, screen_size.y), "AirHockey");
    window.setVerticalSyncEnabled(false);
    window.setFramerateLimit(30);
    AHManager game (window);
    game.startGame();
    return 0;
}
