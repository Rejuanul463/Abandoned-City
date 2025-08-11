#pragma once
#include<SFML/Graphics.hpp>
#include"Entity.hpp"
#include"Hbox.hpp"
#include "Player.hpp"

class Hpress : public Entity{
public:
    bool goDown,pressCollide;
    Hpress(float X,float Y,float W,float H,sf::Texture& t);
    void moving(float yPos);
    void smashed(float pX,float pY);
};
