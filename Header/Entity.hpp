#pragma once
#include<SFML/Graphics.hpp>
#include"Box.hpp"
#include"Tbox.hpp"
#include"Rbox.hpp"
#include"Bbox.hpp"
#include<vector>
#include"Sarea.hpp"
#include"BombBox.hpp"
#include"Hbox.hpp"

class Entity : public sf::Sprite{
public:
    sf::Vector2f velocity,Size,framesize,framesamount;
    std::vector<sf::IntRect> frames;
    std::vector<sf::IntRect> BFrames;
    Box box;
    Tbox Pt;
    Rbox rA;
    Bbox bB;
    Sarea Sa;
    BombBox Bmb;
    Hbox hb;
};


