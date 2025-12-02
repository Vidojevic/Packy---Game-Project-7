#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Text.hpp>

#ifndef GAMEUICOMPONENTS_H
#define GAMEUICOMPONENTS_H


///----------------------------------------------------------------  S P R I T E  C O M P O N E N T  -------------------------------------------------------------------------------
class GameUIComponents
{
//Data Members:
public:
    sf::Sprite sprite;       //Sprite.
    bool       isActive;     //Is sprite active.


//Constructor-Destructor:
public:
    GameUIComponents()
                     : isActive(false) {};

    virtual ~GameUIComponents(){};
};


///-----------------------------------------------------------------  T E X T  C O M P O N E N T  ----------------------------------------------------------------------------------
class TextComponent
{
//Data Members:
public:
    sf::Text text;         //Text.
    bool     isActive;     //Is text active.


//Constructor-Destructor:
public:
    TextComponent()
                     : isActive(false) {};

    virtual ~TextComponent(){};
};


#endif // GAMEUICOMPONENTS_H
