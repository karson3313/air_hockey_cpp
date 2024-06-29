#include "Puck.h"

 Puck::Puck(sf::Vector2i &ssize, sf::Vector2i &ofs, int &up_sc, int &down_sc) :
 screen_size(ssize), offset(ofs), generator(random()), up_score(up_sc), down_score(down_sc) {
     speed = 300.f;
     position = {float(screen_size.x/2), float(screen_size.y/2)};
     size = 20;
     position = sf::Vector2f(screen_size.x / 2.0f, screen_size.y / 2.0f);
     speed = 400.0f;
     state = IN_PROGRESS;
     float angle;
     std::uniform_real_distribution<float> first_quarter(M_PI / 6, M_PI / 3);
     std::uniform_real_distribution<float> second_quarter(2 * M_PI / 3, 5 * M_PI / 6);
     std::uniform_real_distribution<float> third_quarter(7 * M_PI / 6, 4 * M_PI / 3);
     std::uniform_real_distribution<float> fourth_quarter(5 * M_PI / 3, 11 * M_PI / 6);
     std::uniform_int_distribution possibility(0, 3);
     int pos = possibility(generator);
     switch(pos){
         case 0:
             angle = first_quarter(generator);
             break;
         case 1:
             angle = second_quarter(generator);
             break;
         case 2:
             angle = third_quarter(generator);
             break;
         case 3:
             angle = fourth_quarter(generator);
             break;
      }
     direction = sf::Vector2f(std::cos(angle), std::sin(angle));
}

void Puck::slide(sf::Time time) {
    if(state == IN_PROGRESS)
     position += direction * speed * time.asSeconds();
}

void Puck::wallCollision(){
    if(state == IN_PROGRESS) {
        if (position.x <= offset.x) {
            direction.x = -direction.x;
            position.x = offset.x + 5;
        }
        if (position.x + 40 >= screen_size.x - offset.x) {
            direction.x = -direction.x;
            position.x = screen_size.x - offset.x - 45;
        }
        if (position.y <= offset.y) {
            direction.y = -direction.y;
            position.y = offset.y + 5;
        }
        if (position.y + 40 >= screen_size.y - offset.y) {
            direction.y = -direction.y;
            position.y = screen_size.y - offset.y - 45;
        }
    }
}

void Puck::stickCollision(Stick &stick) {
    // zderzenie z boku
    if (stick.getBeginPosition().y >= position.y && position.y + 40 >= stick.getEndPosition().y){
        //lewa
        if(stick.getBeginPosition().x <= position.x + 40 && position.x + 40 <= stick.getEndPosition().x){
            direction.x = -direction.x;
            position.x = stick.getBeginPosition().x - 45;
        }
            //prawa
        else if(stick.getEndPosition().x >= position.x && position.x >= stick.getBeginPosition().x){
            direction.x = -direction.x;
            position.x = stick.getEndPosition().x - 5;
        }
    }
    //zderzenie od gory lub od dolu
  if (stick.getBeginPosition().x <= position.x + 40 && position.x <= stick.getEndPosition().x){
       //gora
       if(stick.getBeginPosition().y <= position.y + 40 && position.y + 40 <= stick.getEndPosition().y){
           direction.y = -direction.y;
           position.y = stick.getBeginPosition().y - 45;
       }
       //dol
       else if(stick.getEndPosition().y >= position.y && position.y >= stick.getBeginPosition().y){
           direction.y = -direction.y;
           position.y = stick.getEndPosition().y - 5;
       }
   }

}

void Puck::goal() {
    if(state == IN_PROGRESS) {
        //gole
        if (position.x >= 210 && position.x + 40 <= 390) {
            if(position.y <= 90) {
                state = DOWN_WON;
                down_score++;
                return;
            }
            if (position.y + 40 >= 710) {
                state = UP_WON;
                up_score++;
                return;
            }
        }

        //barierki bramek z zewnatrz
        if (position.x + 40 <= 208 && position.x + 40 >= 214){
            //lewa gora
            if(position.y <= 114) {
                direction.x = -direction.x;
                position.x = 163;
            }
            //lewy dol
            else if (position.y + 40 >= 686){
                direction.x = -direction.x;
                position.x = 163;
            }
        }
        else if (position.x <= 396 && position.x >= 388) {
            //prawa gora
            if(position.y <= 114) {
                direction.x = -direction.x;
                position.x = 401;
            }
            //prawy dol
            else if(position.y + 40 >= 686){
                direction.x = -direction.x;
                position.x = 401;
            }
        }
        //barierki frontalnie
        else if((position.x + 40 >= 208 && position.x <= 214) || (position.x + 40 <= 396 && position.x >= 388)) {
            if (position.y <= 114) {
                direction.y = -direction.y;
                position.y = 109;
            }
            else if (position.y + 40 >= 686) {
                direction.y = -direction.y;
                position.y = 651;
            }
        }
    }
}

int Puck::getSize() const {
    return size;
}

sf::Vector2f Puck::getPosition() {
    return position;
}

GameState Puck::getState() {
    return state;
}

int Puck::getUpScore() {
    return up_score;
}

int Puck::getDownScore() {
    return down_score;
}