#include "Stick.h"

Stick::Stick(sf::Vector2i &ssize, sf::Vector2i &ofs, sf::Vector2i beg) : screen_size(ssize), offset(ofs) {
    pos_begin = beg;
    size.y = 10;
    size.x = 100;
    pos_end = {pos_begin.x + size.x, pos_begin.y + size.y};
    speed = 300.0f;
}

void Stick::update(Direction dir, sf::Time time) {
    float distance = speed * time.asSeconds();
    if (dir == RIGHT && (pos_end.x + int(distance)) <= screen_size.x-offset.x-41) {
        pos_begin.x += int(distance);
        pos_end.x += int(distance);
    }
    else if (dir == LEFT && (pos_begin.x - int(distance)) >= offset.x+41) {
        pos_begin.x -= int(distance);
        pos_end.x -= int(distance);
    }
}

sf::Vector2i Stick::getSize() {
    return size;
}

sf::Vector2i Stick::getBeginPosition() {
    return pos_begin;
}

sf::Vector2i Stick::getEndPosition() {
    return pos_end;
}