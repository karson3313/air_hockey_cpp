#include "AHManager.h"
#include "AHMultiView.h"
#include <iostream>

AHManager::AHManager(sf::RenderWindow &win) : window(win) {
    screen_size.x = 600;
    screen_size.y = 800;
    offset.x = 92;
    offset.y = 82; // rozmiar planszy: 416x636 pxl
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
               std::cout << event.mouseButton.x << ", " << event.mouseButton.y << std::endl;
                if (event.mouseButton.x >= 128 && event.mouseButton.x <= 266 && event.mouseButton.y >= 412 &&
                    event.mouseButton.y <= 494) {
                    singleMode();
                }
                else if (event.mouseButton.x >= 338 && event.mouseButton.x <= 478 && event.mouseButton.y >= 412 &&
                         event.mouseButton.y <= 492) {
                    multiplayerMode();
                }
            }
        }
    }
}

void AHManager::multiplayerMode() {
    Puck puck(screen_size, offset);
    Stick stick_up(screen_size, offset, sf::Vector2i{250, 180});
    Stick stick_down(screen_size, offset, sf::Vector2i{250, screen_size.y-180});
    AHMultiView view(puck, stick_up, stick_down, screen_size, offset);
    window.setFramerateLimit(60);
    sf::Clock clock;
    sf::Time time;
    window.clear();
    view.draw(window);
    sf::Event event{};
    AHController controller(stick_up, stick_down, event);
    while (window.isOpen())
    {
        time = clock.restart();
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            controller.play();
        }
            controller.move(time);
            puck.slide(time);
            puck.stickCollision(stick_up);
            puck.stickCollision(stick_down);
            puck.wallCollision();
            window.clear();
            view.draw(window);
            window.display();

    }
}

void AHManager::singleMode() {
    Puck puck(screen_size, offset);

}