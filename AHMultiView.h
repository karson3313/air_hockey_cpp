#ifndef AIRHOCKEY_AHMULTIVIEW_H
#define AIRHOCKEY_AHMULTIVIEW_H
#include "Puck.h"
#include "Stick.h"
#include <string>


class AHMultiView {
    Puck &puck;
    Stick &stick_up;
    Stick &stick_down;
    sf::Vector2i &screen_size;
    sf::Vector2i &offset;
    sf::RectangleShape multi_back, s_up, s_down, multi_back_end;
    sf::CircleShape p_shape;
    sf::Texture multi_background, p_text, s_up_text, s_down_text, multi_background_end;
    sf::Text text, up_score, down_score;
    sf::Font font;
public:
    AHMultiView(Puck &p, Stick &s_u, Stick &s_d, sf::Vector2i &ssize, sf::Vector2i &ofs);
    void draw(sf::RenderWindow& window);
    void drawEnd(sf::RenderWindow& window, sf::Time time, sf::Clock clock, std::string result, std::vector<sf::Vector2i> scores);
    void counter(sf::RenderWindow& window, sf::Time time, sf::Clock clock);
};


#endif //AIRHOCKEY_AHMULTIVIEW_H
