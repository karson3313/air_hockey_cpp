#include "AHMultiView.h"

AHMultiView::AHMultiView(Puck &p, Stick &s_u, Stick &s_d, sf::Vector2i &ssize, sf::Vector2i &ofs) :
puck(p), stick_up(s_u), stick_down(s_d), screen_size(ssize), offset(ofs) {
    back.setSize(sf::Vector2f(screen_size.x - 88, screen_size.y));
    back.setPosition(44,0);
    background.loadFromFile("../back.png"); //source: Canva.com
    back.setTexture(&background);

}

void AHMultiView::draw(sf::RenderWindow& window) {
    window.draw(back);
    window.display();
}