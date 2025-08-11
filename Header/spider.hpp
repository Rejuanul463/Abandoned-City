#pragma once
#include<SFML/Graphics.hpp>
#include<Entity.hpp>
#include"Sarea.hpp"
#include"BombBox.hpp"
#include"Bomb.hpp"

class Spider : public Entity{
private:
    float start[5]={1000,64*120,0,0,0};
    float ending[5]={2200,64*120 +1200,0,0,0};
public:
    int xVel=3;
    bool goRight=true;
    Spider(float X,float Y,float W,float H,sf::Texture& t);
    void moving(float X,Bomb& B);
    void spiderarea();
    void Bombed(Bomb& B);
};
