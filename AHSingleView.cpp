#include "AHSingleView.h"

AHSingleView::AHSingleView(Puck &p, Stick &s_u, Stick &s_d, sf::Vector2i &ssize) :
        puck(p), stick_up(s_u), stick_down(s_d), screen_size(ssize){
    single_back.setSize(sf::Vector2f(float(screen_size.x), float(screen_size.y)));
    single_background.loadFromFile("../single_back.png"); //source: Canva.com
    single_back.setTexture(&single_background);
    p_shape.setRadius(float(puck.getSize()));
    p_shape.setPosition(float(screen_size.x / 2 - puck.getSize()), float(screen_size.y / 2 - puck.getSize()));
    p_text.loadFromFile("../puck.png"); //source: Canva.com
    p_shape.setTexture(&p_text);
    s_up.setSize(sf::Vector2f(float(s_u.getSize().x), float(s_u.getSize().y)));
    s_up.setPosition(float(s_u.getBeginPosition().x), float(s_u.getBeginPosition().y));
    s_up_text.loadFromFile("../stick_up.png"); //source: Canva.com
    s_up.setTexture(&s_up_text);
    s_down.setSize(sf::Vector2f(float(s_d.getSize().x), float(s_d.getSize().y)));
    s_down.setPosition(float(s_d.getBeginPosition().x), float(s_d.getBeginPosition().y));
    s_down_text.loadFromFile("../stick_down.png"); //source: Canva.com
    s_down.setTexture(&s_down_text);
    font.loadFromFile("../mokoto-mokoto-regular-glitch-mark-2-400.ttf"); //source: https://www.freepik.com/font/mokoto
    text.setFont(font);
    text.setCharacterSize(40);
    up_score.setFont(font);
    up_score.setCharacterSize(20);
    down_score.setFont(font);
    down_score.setCharacterSize(20);
    single_back_end.setSize(sf::Vector2f(float(screen_size.x), float(screen_size.y)));
    single_background_end.loadFromFile("../single_back_end.png"); //source: Canva.com
    single_back_end.setTexture(&single_background_end);
}

void AHSingleView::draw(sf::RenderWindow& window) {
    s_up.setPosition(float(stick_up.getBeginPosition().x), float(stick_up.getBeginPosition().y));
    s_down.setPosition(float(stick_down.getBeginPosition().x), float(stick_down.getBeginPosition().y));
    p_shape.setPosition(puck.getPosition());
    up_score.setString("AI's score: " + std::to_string(puck.getUpScore()));
    down_score.setPosition(0, float(screen_size.y - 40));
    down_score.setString("Your score: " + std::to_string(puck.getDownScore()));
    window.draw(down_score);
    window.draw(single_back);
    window.draw(p_shape);
    window.draw(s_up);
    window.draw(s_down);
    window.draw(up_score);
    window.display();
}

void AHSingleView::drawEnd(sf::RenderWindow &window, sf::Time time, sf::Clock clock, const std::string& result, std::vector<sf::Vector2i> scores) {
    while (window.isOpen()) {
        time = clock.getElapsedTime();
        if (time.asSeconds() >= 0 && time.asSeconds() < 1) {
            text.setString(result);
            text.setPosition((float(screen_size.x) - text.getLocalBounds().width) / 2, (float(screen_size.y) - text.getLocalBounds().height) / 2);
            window.draw(text);
        }
        else{
            window.clear();
            window.draw(single_back_end);
            for(int temp = 0; temp < scores.size(); temp++){
                text.setString(std::to_string(int(scores[temp].x)));
                text.setPosition(190 - text.getLocalBounds().width/2, float(temp*60) + float(screen_size.y)/2 + 20);
                window.draw(text);
                text.setString(std::to_string(scores[temp].y));
                text.setPosition(400 - text.getLocalBounds().width/2, float(temp*60) + float(screen_size.y)/2 + 20);
                window.draw(text);
            }
        }
        window.display();
        if (time.asSeconds() >= 5) {
            break;
        }
    }
}

void AHSingleView::counter(sf::RenderWindow &window, sf::Time time, sf::Clock clock) {
    while (window.isOpen()) {
        time = clock.getElapsedTime();
        if (time.asSeconds() >= 1 && time.asSeconds() < 2) {
            text.setString("3");
            text.setPosition((float(screen_size.x) - text.getLocalBounds().width) / 2, (float(screen_size.y) - text.getLocalBounds().height) / 2);
        }
        else if (time.asSeconds() >= 2 && time.asSeconds() < 3) {
            text.setString("2");
            text.setPosition((float(screen_size.x) - text.getLocalBounds().width) / 2, (float(screen_size.y) - text.getLocalBounds().height) / 2);
        }
        else if (time.asSeconds() >= 3 && time.asSeconds() < 4) {
            text.setString("1");
            text.setPosition((float(screen_size.x) - text.getLocalBounds().width) / 2, (float(screen_size.y) - text.getLocalBounds().height) / 2);
        }
        else if (time.asSeconds() >= 4) {
            text.setString("GO!");
            text.setPosition((float(screen_size.x) - text.getLocalBounds().width) / 2, (float(screen_size.y) - text.getLocalBounds().height) / 2);
        }

        window.clear();
        window.draw(single_back);
        window.draw(p_shape);
        window.draw(s_up);
        window.draw(s_down);
        window.draw(up_score);
        window.draw(down_score);
        window.draw(text);
        window.display();

        if (time.asSeconds() >= 5) {
            break;
        }
    }
}