#include"Header/Bomb.hpp"
#include<SFML/Graphics.hpp>
#include"Header/Entity.hpp"
#include"Header/BombBox.hpp"
#include"Header/Maper.hpp"
#include<vector>
extern bool blasted;
Bomb::Bomb(float X,float Y,float W,float H,sf::Texture& t){
    frameRate=5;
    frameCounter=0;
    frameSize.x=192;
    frameSize.y=192;
    for(int y=0;y<4;y++){
    for(int x=0;x<(t.getSize().x / frameSize.x);x++){
            sf::IntRect frm(x*frameSize.x,y*frameSize.y,frameSize.x,frameSize.y);
        BFrames.push_back(frm);
    }
    }
    setTextureRect(BFrames[0]);
    setTexture(t);
    setPosition(X,Y);
}
void Bomb::moving(float pX,float pY,std::vector<Maper>& M){
    move(0,vel);
    Collide(vel,M);

        pickpressed=sf::Keyboard::isKeyPressed(sf::Keyboard::Z);
        drop=sf::Keyboard::isKeyPressed(sf::Keyboard::X);
    if(pX+200 > getPosition().x && pX < getPosition().x +70*2 && pY<getPosition().y+70*2 && pY+200>getPosition().y && pickpressed){
        withPlayer=true;
    }
    if(drop) withPlayer=false;
    if(withPlayer){
        setPosition(pX,pY);
    }
    Bmb.left= getPosition().x;
    Bmb.top=getPosition().y;
    Bmb.right= getPosition().x+140;
    Bmb.bottom=getPosition().y+140;
    if(blasted)
    {
       animate();
    }
    if(frameCounter == 20*frameRate){
            blasted=false;
            frameCounter=0;
    }
}
void Bomb::animate(){
        for(int i=0;i<20;i++){
            if(frameCounter == (i+1)*frameRate)
                setTextureRect(BFrames[i]);
        }

        frameCounter++;
}
void Bomb::Collide(float yVel,std::vector<Maper>& M){
    for(Maper& m: M){
        if(getPosition().y +140> m.box.top && getPosition().y < m.box.bottom &&
           getPosition().x+140 > m.box.left && getPosition().x < m.box.right){
            isCollide=true;
           }
           else{
            isCollide=false;
           }
           if(isCollide){
            if(yVel>0){
                setPosition(getPosition().x,m.box.top-140);
                vel=0;
            }
           }
           else vel=10;
    }
}

