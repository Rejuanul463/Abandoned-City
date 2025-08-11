#pragma once
#include<SFML/Graphics.hpp>
#include "Entity.hpp"
#include "Maper.hpp"
#include "Box.hpp"
#include "pintrap.hpp"
#include "Tbox.hpp"
#include "Rbox.hpp"
#include "Riv.hpp"
#include "Boat.hpp"
#include "spider.hpp"
#include<vector>

class Player : public Entity{
private:
    bool isCollide,faceRight,onGround=false,onBoat=false;
    float speed;
    float jumpH;
    int walkRCounter,walkLCounter,idleLCounter,idleRCounter,walkRFrames,walkLFrames,idleLFrames,idleRFrames,walkRSpeed,walkLSpeed,idleLSpeed,idleRSpeed;
public:
    Player(float X,float Y,float W,float H,sf::Texture& t);
    void input(bool up,bool down,bool left,bool right,std::vector<Maper>& M,std::vector<Riv>& R,Boat& B,Spider& Sp);
    void Collide(float xVel,float yVel,std::vector<Maper>& M);
    void animate();
    void walkR();
    void idleR();
    void idleL();
    void walkL();
    void pinTraped(std::vector<Pintrap>& P);
    void RivShallowed(std::vector<Riv>& R);
    void intrBoat(float xVel,float yVel,Boat& B);
    void Spidered(Spider& Sp);
};
