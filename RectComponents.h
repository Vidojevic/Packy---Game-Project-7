#include <SFML/Graphics.hpp>

#ifndef RECTCOMPONENTS_H
#define RECTCOMPONENTS_H


class RectComponents
{
//Data members:
public:
    sf::RectangleShape rect;          //Grid matrix rectangle.
    sf::Sprite         collectible;   //Collectible sprite.
    unsigned short     id;            //ID.
    unsigned short     walkable;      //Is rect walkable: 0-NO, 1-YES.
    bool               isVisited;     //Is rect currently occupied by player or enemy. Used to initiate collision detection function in Collsion class.
    bool               isFrightColl;  //If frighten collectible, this true.
    bool               isCollected;   //If collectible collected, this true.


//Constructor-Destructor:
public:
    RectComponents() : id(0), walkable(1), isVisited(false), isFrightColl(false), isCollected(false)   {
                                                                                                            //rect
                                                                                                            rect.setSize(sf::Vector2f(50,50));
                                                                                                        };

    virtual ~RectComponents(){};
};

#endif // RECTCOMPONENTS_H
