#include <SFML/System/Vector2.hpp>
#include <string>
#include <vector>

#ifndef IENEMYAI_H
#define IENEMYAI_H


class IEnemyAI
{
//Function members:
public:
    virtual std::vector<std::string>& getNextMoveDirections() = 0;                                                   //Getter for nextMoveDirections vector.

    virtual void                      executeAI(sf::Vector2f argSource, const sf::Vector2f argDestination) = 0;      //Executes enemy AI, resolving the behaviour(movement) of the enemy.

    virtual const std::string         changeDirection() = 0;                                                         //Returns next enemy movement direction.



//Constructor-Destructor:
public:
    IEnemyAI(){};
    virtual ~IEnemyAI(){};
};

#endif // IENEMYAI_H
