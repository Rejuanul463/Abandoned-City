#include"Boat.hpp"
#include<SFML/Graphics.hpp>
#include "Header/Riv.hpp"
#include "Header/Rbox.hpp"
#include "Header/Bbox.hpp"
#include"Header/Maper.hpp"
#include"Header/Box.hpp"
#include "Header/Entity.hpp"
#include<vector>
extern bool bstop,bonRiv,p;
Boat::Boat(float X,float Y,float W,float H,sf::Texture& t){
    setTexture(t);
    setPosition(X,Y);
}
void Boat::moving(bool E,bool Q,std::vector<Maper>& M,std::vector<Riv>& R){
    if(E && bonRiv){
        velocity.x=8*.9;
    }
    else if(Q && bonRiv){
        velocity.x=-8*.9;
    }
    else velocity.x=0;
    velocity.y=8;
    move(velocity.x,0);
    collide(velocity.x,0,M,R);
    move(0,velocity.y);
    collide(0,velocity.y,M,R);

    Boatarea();
}
void Boat::Boatarea(){
    bB.bottom=getPosition().y + 30*4;
    bB.top=getPosition().y;
    bB.left=getPosition().x;
    bB.right=getPosition().x+100*4;
}
void Boat::collide(float xVel ,float yVel,std::vector<Maper>& M,std::vector<Riv>& R){
    for(Maper& m: M ){
        if(getPosition().y+30*4 > m.box.top && getPosition().y < m.box.bottom &&
           getPosition().x+400 > m.box.left && getPosition().x < m.box.right){
            isCollide=true;
           }
           else{
            isCollide=false;
           }
           if(isCollide){
            if(xVel>0){
                setPosition(m.box.left-400,getPosition().y);
                velocity.x=0;
                bstop=true;
            }
            if(xVel<0){
                setPosition(m.box.right,getPosition().y);
                velocity.x=0;
                bstop=true;
            }
            if(yVel>0){
                setPosition(getPosition().x,m.box.top-30*4);
                velocity.y=0;
            }
           }
    }
        for(Riv& r: R){
        if(getPosition().y+30*4 > r.rA.top && getPosition().y < r.rA.bottom &&
           getPosition().x+400 > r.rA.left && getPosition().x < r.rA.right){
            isCollide=true;
            if(!p) bstop=true;
            if(p) bstop=false;
            bonRiv=true;
           }
           else{
            isCollide=false;
            //bonRiv=false;
           }
           if(isCollide){
            if(xVel>0){
                setPosition(r.rA.left-400,getPosition().y);
                velocity.x=0;
            }
            if(xVel<0){
                setPosition(r.rA.right,getPosition().y);
                velocity.x=0;
            }
            if(yVel>0){
                setPosition(getPosition().x,r.rA.top-30*4);
                velocity.y=0;
            }
           }
    }
}
