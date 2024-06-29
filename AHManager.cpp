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
    flag = true;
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
                    multiplayerMode(0,0);
                }
            }
        }
    }
}

void AHManager::multiplayerMode(int up_score, int down_score) {
    Puck puck(screen_size, offset, up_score, down_score);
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
            if(event.type == sf::Event::KeyPressed){
                if (event.key.code == sf::Keyboard::Enter) {
                    flag = true;
                    multiplayerMode(0,0);
                }
            }
            controller.play();
        }
        if(puck.getState() == IN_PROGRESS) {
            controller.move(time);
            puck.slide(time);
            puck.stickCollision(stick_up);
            puck.stickCollision(stick_down);
            puck.wallCollision();
            puck.goal();
            window.clear();
            view.draw(window);
            window.display();
        }
        else {
            if(puck.getDownScore() + puck.getUpScore() >=5 && flag){
                readScores(puck, scores);
                if(puck.getUpScore() > puck.getDownScore())
                    view.drawEnd(window, time, clock, "Pink won!", scores);
                else if(puck.getUpScore() < puck.getDownScore())
                    view.drawEnd(window, time, clock, "Blue won!", scores);
                else
                    view.drawEnd(window, time, clock, "Draw!", scores);
                saveScores(puck, scores);
                scores.clear();
                flag = false;
                break;
            }
            else if (flag){
                view.counter(window, time, clock);
                multiplayerMode(puck.getUpScore(), puck.getDownScore());
            }
        }
    }
}

void AHManager::singleMode() {


}

void AHManager::readScores(Puck &puck, std::vector<sf::Vector2i> &scores) {
    float pink, blue;
    std::ifstream read("../scores.txt");
    if(read.is_open()){
        while(read>>pink>>blue){
            scores.emplace_back(pink, blue);
            //std::cout << length << " " << time_score << std::endl;
        }
        read.close();
    }
    scores.emplace_back(puck.getUpScore(), puck.getDownScore());
}

void AHManager::saveScores(Puck &puck, std::vector <sf::Vector2i> &scores) {
    if (puck.getState() != IN_PROGRESS){
        while(scores.size() >= 5)
            scores.erase(scores.begin());
        std::ofstream save("../scores.txt", std::ios_base::trunc);
        for(int i = 0; i < scores.size(); ++i ){
            save << scores[i].x << " " << scores[i].y << std::endl;
        }
        save.close();
    }
}