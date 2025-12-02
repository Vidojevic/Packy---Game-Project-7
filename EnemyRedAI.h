#include "IEnemyAI.h"
#include "RectComponents.h"
#include "Level.h"
#include "Enemy.h"
#include <queue>
#include <iostream>

#ifndef ENEMYREDAI_H
#define ENEMYREDAI_H


///Red behaviour is: attack(follow) player on his current position for 50 move directions(attack duration), and then retreat to guard position
class EnemyRedAI : public IEnemyAI
{
//Data members:
private:
    std::vector<std::string> nextMoveDirections;               //Stores enemy next move directions.

    std::vector<std::vector<RectComponents>>& refGridMatrix;   //Reference to Level->gridMatrix vector of vectors.

    unsigned short           currentLevel;                     //Current level. (changed for every level)

    sf::Vector2u             guardPosition;                    //Enemy default(scatter, guarding) position(index). (changed for every level)
    sf::Vector2u             basePosition;                     //Enemy base position. (changed for every level)

    unsigned short           maxAttackDuration;                //How long attack mode is active. (changed for every level)
    unsigned short           attackDuration;                   //The current duration of attack. When maxAttackDuration reached, enemy returns to guard position at right-up corner.
                                                               //Used in executeAI to count sizes of nextMoveDirections vector. (changed for every level)

    bool                     isAttack;                         //Current enemy mode: true-chase player, false-scatter(returning to guard position, up-right corner(1,17 index)).

    Enemy&                   refEnemy;                         //Reference to red enemy.


//Function members:
public:
//getters & setters:
    std::vector<std::string>& getNextMoveDirections()override;                 //Getter for nextMoveDirections vector.

public:
//execute AI
    void executeAI(const sf::Vector2f argSourcePosition,                       //Executes enemy AI, resolving the behaviour(movement) of the enemy.
                   const sf::Vector2f argDestinationPosition)override;
//change direction
    const std::string changeDirection()override;                               //Returns next move direction from nextMoveDirections vector and updates direction variable in Enemy class.

private:
//AI states:
    inline void normalStateAI(sf::Vector2u& argSource,                         //Normal state enemy AI(attack and guarding).
                              sf::Vector2u& argDestination);
    inline void frightenStateAI(sf::Vector2u& argSource,                       //Frighten state enemy AI(random movement).
                                sf::Vector2u& argDestination);
    inline void deadStateAI(sf::Vector2u& argSource,                           //Dead state enemy AI(return to enemy base).
                            sf::Vector2u& argDestination);

//shortest path
    void shortestPathToTarget(sf::Vector2u       argSource,                    //Calculates shortest path to target(player) using BFS algorythm.
                              sf::Vector2u       argDestination);              //Arg 1: source tile matrix index,   Arg 2: destination tile matrix index
//move direction resolution
    void movementDirectionResolution(std::vector<unsigned short>& child,       //Direction movement resolution after shortestPathToTarget calculated.
                                     std::vector<unsigned short>& parent,      //Populates nextMoveDirections queue with movement directions.
                                     std::vector<std::string>&    direction,   //Used in shortestPathToTarget function.
                                     const unsigned short         argDestinationID);
//start directions
    void startDirections();                                                     //When enemy created, he gets directions(only left and right), so he can stay in enemy base for a given time
                                                                                //before he gets out and start his behaviuor.
//guarding directions
    void guardingDirections();                                                  //Fills nextMoveDirections vector with guarding directions when enemy on guard(scatter).
                                                                                //Right-up corner guard position.
    void guardDirectionsLevelOne();                                             //Guard directions for level 1.
    void guardDirectionsLevelTwo();                                             //Guard directions for level 2.

private:
//find occupied tile index
    const sf::Vector2u findOccupiedTileIndex(sf::Vector2f argEntityPosition);   //Finds tile in 2d grid array that is occupied by entity(player or enemy), and returns index of that tile in 2d array.
//reset visited tiles
    void resetVisitedTiles();                                                   //Resets visited tiles to not-visited after shortestPathToTarget function finishes. Used in executeAI function.



//Constructor-Destructor:
public:
    EnemyRedAI(std::vector<std::vector<RectComponents>>& argGridMatrix, Enemy& argRedEnemy,
               const unsigned short argLevelNumber,   const unsigned short argMaxAttackDuration,
               const sf::Vector2u   argGuardPosition, const sf::Vector2u   argBasePosition);

    virtual ~EnemyRedAI();
};

#endif // ENEMYREDAI_H
