#include "AHManager.h"
#include "AHMultiView.h"
#include <iostream>

AHManager::AHManager(sf::RenderWindow &win) : window(win) {
    screen_size.x = 600;
    screen_size.y = 800;
    offset.x = 108;
    offset.y = 108; // rozmiar planszy: 386x586 pxl
    st.setSize(sf::Vector2f(float(screen_size.x - 88), float(screen_size.y))); //rozmiar zdjecia: 512x800 pxl
    start.loadFromFile("../start.png"); //source: Canva.com
    st.setTexture(&start);
    st.setPosition(44, 0);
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
               std::cout << event.mouseButton.x << ", " << event.mouseButton.y << std::endl;
                if (event.mouseButton.x >= 140 && event.mouseButton.x <= 272 && event.mouseButton.y >= 410 &&
                    event.mouseButton.y <= 482) {
                    singleMode();
                }
                else if (event.mouseButton.x >= 338 && event.mouseButton.x <= 468 && event.mouseButton.y >= 412 &&
                         event.mouseButton.y <= 486) {
                    multiplayerMode();
                }
            }
        }
    }
}

void AHManager::multiplayerMode() {
    Puck puck(screen_size, offset);
    Stick stick_up(screen_size);
    Stick stick_down(screen_size);
    AHMultiView view(puck, stick_up, stick_down, screen_size, offset);
    window.clear();
    view.draw(window);
}

void AHManager::singleMode() {
    Puck puck(screen_size, offset);

}