#pragma once
#include<SFML/Graphics.hpp>
#include"Entity.hpp"
#include "Rbox.hpp"
#include "Riv.hpp"
#include "Bbox.hpp"
#include"Maper.hpp"
#include<vector>

class Boat : public Entity{
private:
    sf::Vector2f velocity;
    bool isCollide;
public:
    Boat(float X,float Y,float W,float H,sf::Texture& t);
    void moving(bool E,bool Q,std::vector<Maper>& M,std::vector<Riv>& R);
    void Boatarea();
    void collide(float xVel,float yVel,std::vector<Maper>& M,std::vector<Riv>& R);
};
