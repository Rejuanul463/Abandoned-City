#include"Riv.hpp"
#include"Header/Entity.hpp"
#include<SFML/Graphics.hpp>

Riv::Riv(float X,float Y,float W,float H,sf::Texture& t){
    Size.x=W;
    Size.y=H;

    rA.bottom=Y+ Size.y;
    rA.top=Y;
    rA.left=X;
    rA.right=X+Size.x;

    setTexture(t);
    setPosition(X,Y);
}
