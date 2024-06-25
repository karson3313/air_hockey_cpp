#ifndef AIRHOCKEY_AHMULTIVIEW_H
#define AIRHOCKEY_AHMULTIVIEW_H
#include "Puck.h"
#include "Stick.h"


class AHMultiView {
    Puck &puck;
    Stick &stick_up;
    Stick &stick_down;
    sf::Vector2i &screen_size;
    sf::Vector2i &offset;
    sf::RectangleShape back;
    sf::Texture background;
    sf::Text text;
    sf::Font font;
public:
    AHMultiView(Puck &p, Stick &s_u, Stick &s_d, sf::Vector2i &ssize, sf::Vector2i &ofs);
    void draw(sf::RenderWindow& win);
};


#endif //AIRHOCKEY_AHMULTIVIEW_H
