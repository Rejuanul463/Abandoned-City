#include<iostream>
#include "Player.hpp"
#include<SFML/Graphics.hpp>
#include "Header/Entity.hpp"
#include "Header/Maper.hpp"
#include "Header/Box.hpp"
#include<vector>
#include "Header/Tbox.hpp"
#include "Header/pintrap.hpp"
#include<iostream>
#include "Header/Riv.hpp"
#include "Header/Rbox.hpp"
#include "Header/Boat.hpp"
#include "Header/spider.hpp"
#include"Header/Hpress.hpp"
#include"Header/Hbox.hpp"

extern float aG,mG;
extern bool isTraped,attboat,bstop,bonRiv,p;
Player::Player(float X,float Y,float W,float H,sf::Texture& t){
    jumpH=20;
    speed=8;
    Size.x=W;
    Size.y=H;

    faceRight=true;
    walkRCounter=0;
    idleRCounter=0;
    idleLCounter=0;
    walkLCounter=0;

    walkRFrames=10;
    walkLFrames=10;
    idleRFrames=5;
    idleLFrames=5;

    walkRSpeed=6;
    idleRSpeed=13;
    idleLSpeed=13;
    walkLSpeed=6;

    framesize.x=200;
    framesize.y=200;

    framesamount.x= t.getSize().x/framesize.x;
    framesamount.y=t.getSize().y/framesize.y;
    for(int y=0;y<framesamount.y;y++){
        for(int x=0;x<framesamount.x;x++){
            sf::IntRect frame(x*framesize.x,y*framesize.y,framesize.x,framesize.y);
            frames.push_back(frame);
        }
    }

    setTextureRect(frames[0]);
    setTexture(t);
    setPosition(X,Y);
}
void Player::input(bool up,bool down,bool left,bool right,std::vector<Maper>& M,std::vector<Riv>& R,Boat& B,Spider& Sp){
    if(up && onGround){
            velocity.y=jumpH*-1;
    }
    if(!onGround){
        velocity.y +=aG;
        if(velocity.y > mG){
            velocity.y = mG;
        }
    }
    if(right){
        velocity.x=.9;
    }
    if(left){
        velocity.x=-.9;
    }
    if(!left && !right){
        velocity.x=0;
    }
    move(velocity.x*speed,0);
    Collide(velocity.x*speed,0,M);
    onGround=false;
    intrBoat(velocity.x,0,B);
    move(0,velocity.y);
    Collide(0,velocity.y*speed,M);

    intrBoat(0,velocity.y,B);

    RivShallowed(R);
    Spidered(Sp);

    animate();
    if(isTraped){
        if(getPosition().x<64*120){ setPosition(120,600); isTraped=false;}
        if(getPosition().x>64*120){ setPosition(63*120,500); isTraped=false;}

    }
}
void Player::Collide(float xVel,float yVel,std::vector<Maper>& M){
    for(Maper& m: M){
        if(getPosition().y+Size.y-8.f > m.box.top && getPosition().y < m.box.bottom &&
           getPosition().x+Size.x-13*4 > m.box.left && getPosition().x+15*4 < m.box.right){
            isCollide=true;
           }
           else{
            isCollide=false;
           }
           if(isCollide){
            if(xVel>0){
                setPosition(m.box.left-Size.x+13*4,getPosition().y);
                velocity.x=0;
            }
            if(xVel<0){
                setPosition(m.box.right-15*4,getPosition().y);
                velocity.x=0;
            }
            if(yVel>0){
                setPosition(getPosition().x,m.box.top-Size.y+8.f);
                velocity.y=0;
                onGround=true;
            }
            if(yVel<0){
                setPosition(getPosition().x,m.box.bottom);
                velocity.y=0;
            }
           }
    }
}
void Player::animate(){
    if(velocity.x>0){
        faceRight=true;
    }
    if(velocity.x<0)
        faceRight=false;
    if(faceRight){
        if(velocity.x>0)
        {
            walkR();
        }
        else{
            idleR();
        }
    }
    else{
        if(velocity.x<0)
        {
            walkL();
        }
        else{
            idleL();
        }
    }
    if(onBoat){
        setTextureRect(frames[0]);
    }
}
void Player::walkR(){
    for(int i=0 ;i<walkRFrames;i++)
        if(walkRCounter == (i+1)*walkRSpeed)
            setTextureRect(frames[i]);

        if(walkRCounter == walkRFrames*walkRSpeed)
            walkRCounter=0;
        walkRCounter++;
}

void Player::idleR(){
    for(int i=0 ;i<idleRFrames;i++)
        if(idleRCounter == (i+1)*idleRSpeed)
            setTextureRect(frames[i+walkRFrames+walkLFrames]);

        if(idleRCounter == idleRFrames*idleRSpeed)
            idleRCounter=0;
        idleRCounter++;
}
void Player::idleL(){
        for(int i=0 ;i<idleLFrames;i++)
        if(idleLCounter == (i+1)*idleLSpeed)
            setTextureRect(frames[i+walkRFrames+walkLFrames+idleLFrames]);

        if(idleLCounter == idleLFrames*idleLSpeed)
            idleLCounter=0;
        idleLCounter++;
}
void Player::walkL(){
    for(int i=0;i<walkLFrames;i++)
        if(walkLCounter == (i+1)*walkLSpeed)
            setTextureRect(frames[i+walkRFrames]);

        if(walkLCounter == walkLFrames*walkLSpeed)
            walkLCounter=0;
        walkLCounter++;
}

void Player::pinTraped(std::vector<Pintrap>& P){
    for(Pintrap& p: P){
        if(getPosition().y+Size.y-2.f > p.Pt.top && getPosition().y < p.Pt.bottom &&
           getPosition().x+Size.x-13*4 > p.Pt.left && getPosition().x+15*4 < p.Pt.right){
            isTraped=true;
           }
    }
}
void Player::RivShallowed(std::vector<Riv>& R){
        for(Riv& r: R){
            if(getPosition().y+Size.y-2.f > r.rA.top && getPosition().y < r.rA.bottom &&
            getPosition().x+Size.x-13*4 > r.rA.left && getPosition().x+15*4 < r.rA.right){
                velocity.y=.2;
                onGround=false;
            }
    }
}
void Player::intrBoat(float xVel,float yVel,Boat& B){
    if(getPosition().y+Size.y-8.f > B.bB.top && getPosition().y < B.bB.bottom &&
    getPosition().x+Size.x-13*4 > B.bB.left && getPosition().x+15*4 < B.bB.right){
        if(yVel>0){
                setPosition(getPosition().x,B.bB.top-Size.y+10*4);
                velocity.y=0;
                onGround=true;
                if(bonRiv)
                    onBoat=true;
        }
        else
            onBoat=false;
        if(attboat){
            if(xVel!=0 && bstop==false){
                B.setPosition(getPosition().x+Size.x-13*4,B.getPosition().y);
            }
        }
    }

}
void Player::Spidered(Spider& Sp){
    if(getPosition().y+Size.y-2.f > Sp.Sa.top && getPosition().y < Sp.Sa.bottom &&
        getPosition().x+Size.x-13*4 > Sp.Sa.left && getPosition().x+15*4 < Sp.Sa.right){
        isTraped=true;
    }
}


