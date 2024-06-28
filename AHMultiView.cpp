#include "AHMultiView.h"

AHMultiView::AHMultiView(Puck &p, Stick &s_u, Stick &s_d, sf::Vector2i &ssize, sf::Vector2i &ofs) :
puck(p), stick_up(s_u), stick_down(s_d), screen_size(ssize), offset(ofs) {
    back.setSize(sf::Vector2f(float(screen_size.x), float(screen_size.y)));
    background.loadFromFile("../back.png"); //source: Canva.com
    back.setTexture(&background);
    p_shape.setRadius(float(puck.getSize()));
    p_shape.setPosition(float(screen_size.x/2 - puck.getSize()), float(screen_size.y/2 - puck.getSize()));
    p_text.loadFromFile("../puck.png"); //source: Canva.com
    p_shape.setTexture(&p_text);
    s_up.setSize(sf::Vector2f (float(s_u.getSize().x), float(s_u.getSize().y)));
    s_up.setPosition(float(s_u.getBeginPosition().x), float(s_u.getBeginPosition().y));
    s_up_text.loadFromFile("../stick_up.png"); //source: Canva.com
    s_up.setTexture(&s_up_text);
    s_down.setSize(sf::Vector2f (float(s_d.getSize().x), float(s_d.getSize().y)));
    s_down.setPosition(float(s_d.getBeginPosition().x), float(s_d.getBeginPosition().y));
    s_down_text.loadFromFile("../stick_down.png"); //source: Canva.com
    s_down.setTexture(&s_down_text);
    font.loadFromFile("../mokoto-mokoto-regular-glitch-mark-2-400.ttf"); //source: https://www.freepik.com/font/mokoto
    text.setFont(font);

}

void AHMultiView::draw(sf::RenderWindow& window) {
    s_up.setPosition(float(stick_up.getBeginPosition().x), float(stick_up.getBeginPosition().y));
    s_down.setPosition(float(stick_down.getBeginPosition().x), float(stick_down.getBeginPosition().y));
    p_shape.setPosition(puck.getPosition());
    window.draw(back);
    window.draw(p_shape);
    window.draw(s_up);
    window.draw(s_down);
    window.display();
}
