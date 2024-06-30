#ifndef AIRHOCKEY_AHMANAGER_H
#define AIRHOCKEY_AHMANAGER_H
#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics.hpp>
#include <fstream>
#include "Puck.h"
#include "Stick.h"
#include "Puck.h"
#include "AHMultiController.h"
#include "AHSingleController.h"


class AHManager {
    sf::Vector2i screen_size;
    sf::Vector2i offset;
    sf::RenderWindow &window;
    sf::RectangleShape st;
    sf::Texture start;
    bool flag;
    std::vector <sf::Vector2i> scores;
public:
    explicit AHManager(sf::RenderWindow& win);
    void startGame();
    void multiplayerMode(int up_score, int down_score);
    void singleMode(int up_score, int down_score);
    static void readScores(Puck &puck, std::vector<sf::Vector2i> &scores, const std::string& file_name);
    static void saveScores(Puck &puck, std::vector<sf::Vector2i> &scores, const std::string& file_name);
};


#endif //AIRHOCKEY_AHMANAGER_H
