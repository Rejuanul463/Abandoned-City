#pragma once
#include<SFML/Graphics.hpp>
#include "Entity.hpp"
#include "Box.hpp"

class Pintrap : public Entity{
public:
    Pintrap(float X,float Y,float W,float H,sf::Texture& t);
};
