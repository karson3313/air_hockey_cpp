#include "Puck.h"

 Puck::Puck(sf::Vector2i &ssize, sf::Vector2i &ofs, int &up_sc, int &down_sc) :
 screen_size(ssize), offset(ofs), generator(random()), up_score(up_sc), down_score(down_sc) {
     float centre_x = float(screen_size.x)/2;
     float centre_y = float(screen_size.y)/2;
     position = {centre_x, centre_y};
     size = 20;
     diameter = 40.0f;
     position = sf::Vector2f(centre_x, centre_y);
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
         default:
             angle = M_PI / 6;
             break;
      }
     direction = sf::Vector2f(std::cos(angle), std::sin(angle));
}

void Puck::slide(sf::Time time) {
    if(state == IN_PROGRESS)
     position += direction * speed * time.asSeconds();
}

void Puck::wallCollision(){
    auto o_x = float(offset.x);
    auto o_y = float(offset.y);
    auto s_x = float(screen_size.x);
    auto s_y = float(screen_size.y);
    if(state == IN_PROGRESS) {
        if (position.x <= o_x) {
            direction.x = -direction.x;
            position.x = o_x + 1;
        }
        if (position.x + diameter >= s_x - o_x) {
            direction.x = -direction.x;
            position.x = s_x - o_x - diameter - 1;
        }
        if (position.y <= o_y) {
            direction.y = -direction.y;
            position.y = o_y + 1;
        }
        if (position.y + diameter >= s_y - o_y) {
            direction.y = -direction.y;
            position.y = s_y - o_y - diameter - 1;
        }
    }
}

void Puck::stickCollision(Stick &stick) {
    float sbp_x = static_cast<float>(stick.getBeginPosition().x);
    float sbp_y = static_cast<float>(stick.getBeginPosition().y);
    float sep_x = static_cast<float>(stick.getEndPosition().x);
    float sep_y = static_cast<float>(stick.getEndPosition().y);
    //zderzenie od gory lub od dolu
    if (position.x + diameter >= sbp_x && position.x <= sep_x){
        //gora
        if(position.y + diameter >= sbp_y && position.y + diameter < sep_y + 5){
            direction.y = -direction.y;
            position.y = sbp_y - diameter - 1;
        }
            //dol
        if(position.y <= sep_y && position.y > sbp_y - 5){
            direction.y = -direction.y;
            position.y = sep_y + 1;
        }
    }
    // zderzenie z boku
    else if (position.y + float(size) > sbp_y && position.y + float(size) < sep_y){
        //lewa
        if(position.x + diameter >= sbp_x && position.x < sbp_x){
            direction.x = -direction.x;
            position.x = sbp_x - diameter - 1;
        }
            //prawa
        if(position.x <= sep_x && position.x > sep_x - diameter){
            direction.x = -direction.x;
            position.x = sep_x + 1;
        }
    }
}

void Puck::goal() {
    if(state == IN_PROGRESS) {
        //gole
        if (position.x > 214 && position.x + diameter < 388) {
            if(position.y <= 90) {
                state = DOWN_WON;
                down_score++;
                return;
            }
            if (position.y + diameter >= 710) {
                state = UP_WON;
                up_score++;
                return;
            }
        }
        if(position.x <= 214 && position.x > 211){
            if(position.y <= 114) {
                state = DOWN_WON;
                down_score++;
                return;
            }
            if (position.y + diameter >= 686) {
                state = UP_WON;
                up_score++;
                return;
            }
        }
        if(position.x + diameter >= 388 && position.x + diameter < 391){
            if(position.y <= 114) {
                state = DOWN_WON;
                down_score++;
                return;
            }
            if (position.y + diameter >= 686) {
                state = UP_WON;
                up_score++;
                return;
            }
        }

        //barierki bramek z zewnatrz
        if (position.x + diameter <= 208 && position.x + diameter > 211){
            //lewa gora
            if(position.y <= 114) {
                direction.x = -direction.x;
                position.x = 207 - diameter;
            }
                //lewy dol
            else if (position.y + diameter >= 686){
                direction.x = -direction.x;
                position.x = 207 - diameter;
            }
        }
        else if (position.x <= 396 && position.x > 391) {
            //prawa gora
            if(position.y <= 114) {
                direction.x = -direction.x;
                position.x = 397;
            }
                //prawy dol
            else if(position.y + diameter >= 686){
                direction.x = -direction.x;
                position.x = 397;
            }
        }
            //barierki frontalnie
        else if((position.x + diameter > 208 && position.x < 214) || (position.x + diameter < 396 && position.x > 388)) {
            if (position.y <= 114) {
                direction.y = -direction.y;
                position.y = 115;
            }
            else if (position.y + diameter >= 686) {
                direction.y = -direction.y;
                position.y = 685 - diameter;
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

int Puck::getUpScore() const {
    return up_score;
}

int Puck::getDownScore() const {
    return down_score;
}