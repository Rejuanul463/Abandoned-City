#include"Hpress.hpp"
#include<SFML/Graphics.hpp>
#include"Header/Entity.hpp"
#include"Header/Hbox.hpp"
#include "Header/Player.hpp"

extern bool isTraped;
Hpress::Hpress(float X,float Y,float W,float H,sf::Texture& t){
    setTexture(t);
    setPosition(X,Y);
}
void Hpress::moving(float yPos){
    if(yPos<-400){
        goDown=true;
    }
    if(yPos> 200){
        goDown=false;
    }
    if(goDown) move(0,10);
    else move(0,-2);
    hb.left=getPosition().x+20;
    hb.right=getPosition().x+360-20;
    hb.top=getPosition().y;
    hb.bottom=getPosition().y+400-100;
}
void Hpress::smashed(float pX,float pY){
    if(pX < hb.right && pX + 200>hb.left && pY+200 >hb.top && pY < hb.bottom ){
        isTraped=true;
       }
}

