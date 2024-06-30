#include "AHManager.h"
#include "AHMultiView.h"
#include "AHSingleView.h"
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
               //std::cout << event.mouseButton.x << ", " << event.mouseButton.y << std::endl;
                if (event.mouseButton.x >= 128 && event.mouseButton.x <= 266 && event.mouseButton.y >= 412 &&
                    event.mouseButton.y <= 494) {
                    singleMode(0,0);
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
    AHMultiView view(puck, stick_up, stick_down, screen_size);
    window.setFramerateLimit(60);
    sf::Clock clock;
    sf::Time time;
    window.clear();
    view.draw(window);
    sf::Event event{};
    AHMultiController controller(stick_up, stick_down, event);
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
            controller.multiPlay();
        }
        if(puck.getState() == IN_PROGRESS) {
            controller.multiMove(time);
            puck.slide(time);
            puck.goal();
            puck.stickCollision(stick_up);
            puck.stickCollision(stick_down);
            puck.wallCollision();
            window.clear();
            view.draw(window);
            window.display();
        }
        else {
            window.clear();
            view.draw(window);
            window.display();
            if(puck.getDownScore() + puck.getUpScore() >=6 && flag){
                readScores(puck, scores, "../multi_scores.txt");
                if(puck.getUpScore() > puck.getDownScore())
                    view.drawEnd(window, time, clock, "Pink won!", scores);
                else if(puck.getUpScore() < puck.getDownScore())
                    view.drawEnd(window, time, clock, "Blue won!", scores);
                else
                    view.drawEnd(window, time, clock, "Draw!", scores);
                saveScores(puck, scores, "../multi_scores.txt");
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

void AHManager::singleMode(int up_score, int down_score) {
    Puck puck(screen_size, offset, up_score, down_score);
    Stick stick_up(screen_size, offset, sf::Vector2i{250, 180});
    Stick stick_down(screen_size, offset, sf::Vector2i{250, screen_size.y-180});
    AHSingleView view(puck, stick_up, stick_down, screen_size, offset);
    window.setFramerateLimit(60);
    sf::Clock clock;
    sf::Time time;
    window.clear();
    view.draw(window);
    sf::Event event{};
    AHSingleController controller(stick_up, stick_down, event);
    while (window.isOpen())
    {
        time = clock.restart();
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            if(event.type == sf::Event::KeyPressed){
                if (event.key.code == sf::Keyboard::Enter) {
                    flag = true;
                    singleMode(0,0);
                }
            }
            controller.singlePlay();
            controller.aiPlay(puck);
        }
        if(puck.getState() == IN_PROGRESS) {
            controller.singleMove(time);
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
            if(puck.getDownScore() + puck.getUpScore() >=6 && flag){
                readScores(puck, scores, "../single_scores.txt");
                if(puck.getUpScore() > puck.getDownScore())
                    view.drawEnd(window, time, clock, "You lost!", scores);
                else if(puck.getUpScore() < puck.getDownScore())
                    view.drawEnd(window, time, clock, "You won!", scores);
                else
                    view.drawEnd(window, time, clock, "Draw!", scores);
                saveScores(puck, scores, "../single_scores.txt");
                scores.clear();
                flag = false;
                break;
            }
            else if (flag){
                view.counter(window, time, clock);
                singleMode(puck.getUpScore(), puck.getDownScore());
            }
        }
    }

}

void AHManager::readScores(Puck &puck, std::vector<sf::Vector2i> &scores, const std::string& file_name) {
    float pink, blue;
    std::ifstream read(file_name);
    if(read.is_open()){
        while(read>>pink>>blue){
            scores.emplace_back(pink, blue);
        }
        read.close();
    }
    scores.emplace_back(puck.getUpScore(), puck.getDownScore());
}

void AHManager::saveScores(Puck &puck, std::vector <sf::Vector2i> &scores, const std::string& file_name) {
    if (puck.getState() != IN_PROGRESS){
        while(scores.size() >= 5)
            scores.erase(scores.begin());
        std::ofstream save(file_name, std::ios_base::trunc);
        for(auto & score : scores){
            save << score.x << " " << score.y << std::endl;
        }
        save.close();
    }
}