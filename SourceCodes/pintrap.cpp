#include "pintrap.hpp"
#include<SFML/Graphics.hpp>
#include "Header/Entity.hpp"

Pintrap::Pintrap(float X,float Y,float W,float H,sf::Texture& t){
    Size.x=W;
    Size.y=H;

    Pt.top= Y+30;
    Pt.bottom=Y+ Size.y;
    Pt.left=X;
    Pt.right=X+Size.x;

    setTexture(t);
    setPosition(X,Y);
}
