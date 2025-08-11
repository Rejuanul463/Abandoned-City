#pragma once
#include<SFML/Graphics.hpp>
#include"Entity.hpp"
#include"Rbox.hpp"

class Riv: public Entity{
public:
    Riv(float X,float Y,float W,float H,sf::Texture& t);
};
