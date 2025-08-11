#pragma once
#include<SFML/Graphics.hpp>
#include"Entity.hpp"
#include"BombBox.hpp"
#include"Maper.hpp"

class Bomb : public Entity{
private:
    bool isCollide;
    int vel=5;
public:
    sf::Vector2f frameSize;
    int frameRate,frameCounter;
    bool withPlayer=false,pickpressed=false,drop=false;
    Bomb(float X,float Y,float W,float H,sf::Texture& t);
    void moving(float pX,float pY,std::vector<Maper>& M);
    void animate();
    void Collide(float yVel,std::vector<Maper>& M);
};
