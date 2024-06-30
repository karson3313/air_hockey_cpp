#ifndef AIRHOCKEY_PUCK_H
#define AIRHOCKEY_PUCK_H
#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics.hpp>
#include <cmath>
#include <cstdlib>
#include <random>
#include "Stick.h"

enum GameState {IN_PROGRESS, UP_WON, DOWN_WON};

class Puck {
    int size;
    float diameter;
    float speed;
    sf::Vector2f position;
    sf::Vector2f direction;
    sf::Vector2i &screen_size;
    sf::Vector2i &offset;
    std::random_device random;
    std::mt19937 generator;
    GameState state;
    int up_score, down_score;
public:
    Puck(sf::Vector2i &ssize, sf::Vector2i &ofs, int &up_sc, int &down_sc);
    void slide(sf::Time time);
    void wallCollision();
    void stickCollision(Stick &stick);
    void goal();
    [[nodiscard]] int getSize() const;
    sf::Vector2f getPosition();
    GameState getState();
    [[nodiscard]] int getUpScore() const;
    [[nodiscard]] int getDownScore() const;
};


#endif //AIRHOCKEY_PUCK_H
