#include "AHManager.h"
#include <iostream>

AHManager::AHManager(sf::RenderWindow &win) : window(win) {
    screen_size.x = 600;
    screen_size.y = 800;
    offset.x = 76;
    offset.y = 106; // rozmiar planszy: 450x590 pxl
    st.setSize(sf::Vector2f(float(screen_size.x), float(screen_size.y)));
    start.loadFromFile("../start.png"); //source: Canva.com
    st.setTexture(&start);
}

void AHManager::startGame() {
    window.draw(st);
    window.display();
    while (window.isOpen())
    {
        sf::Event event{};
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            if (event.type == sf::Event::MouseButtonPressed) {
                //std::cout << event.mouseButton.x << ", " << event.mouseButton.y << std::endl;
                if (event.mouseButton.x >= 114 && event.mouseButton.x <= 268 && event.mouseButton.y >= 412 &&
                    event.mouseButton.y <= 484) {
                    void singleMode();
                }
                else if (event.mouseButton.x >= 342 && event.mouseButton.x <= 496 && event.mouseButton.y >= 412 &&
                         event.mouseButton.y <= 482) {
                    void multiplayerMode();
                }
            }
        }
    }
}

void AHManager::multiplayerMode() {
    Puck puck(screen_size, offset);
}

void AHManager::singleMode() {
    Puck puck(screen_size, offset);
}