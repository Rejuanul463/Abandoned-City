#include "Maper.hpp"
#include<SFML/Graphics.hpp>
#include "Header/Entity.hpp"

Maper::Maper(float X,float Y,float W,float H,sf::Texture& t){
    Size.x=W;
    Size.y=H;

    box.top= Y;
    box.bottom=Y+ Size.y;
    box.left=X;
    box.right=X+Size.x;

    setTexture(t);
    setPosition(X,Y);
}
