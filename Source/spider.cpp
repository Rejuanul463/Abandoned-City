#include "Header/spider.hpp"
#include <SFML/Graphics.hpp>
#include"Header/Entity.hpp"
#include"Header/Sarea.hpp"
#include"Header/BombBox.hpp"
#include"Header/Bomb.hpp"
extern int stage;
extern bool blasted;
Spider::Spider(float X,float Y,float W,float H,sf::Texture& t){
    setTexture(t);
    setPosition(X,Y);
}
void Spider::moving(float X,Bomb& B){
    if(X<start[stage])
    {
        goRight=true;
    }
    if(X>ending[stage]){
        goRight=false;
    }
    if(goRight) move(xVel,0);
    else move(-xVel,0);
    spiderarea();
    Bombed(B);
}
void Spider::spiderarea(){
    Sa.left=getPosition().x;
    Sa.right=getPosition().x+500;
    Sa.top=getPosition().y;
    Sa.bottom=getPosition().y+300;
}
void Spider::Bombed(Bomb& B){
    if(getPosition().x < B.Bmb.right && getPosition().x+500 > B.Bmb.left &&
       getPosition().y < B.Bmb.bottom && getPosition().y+300 > B.Bmb.top){
            blasted=true;
    }
    if(getPosition().x+100 < B.Bmb.right && getPosition().x+500 > B.Bmb.left &&
       getPosition().y < B.Bmb.bottom && getPosition().y+300 > B.Bmb.top){
            setPosition(-1000,-1000);
            xVel=0;
    }
}
