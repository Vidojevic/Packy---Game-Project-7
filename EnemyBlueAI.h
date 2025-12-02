#include "IEnemyAI.h"
#include "RectComponents.h"
#include "Level.h"
#include "Player.h"
#include "Enemy.h"
#include <queue>
#include <iostream>

#ifndef ENEMYBLUEAI_H
#define ENEMYBLUEAI_H


///Blue behaviour is: if player in left-down corner, blue is in left-up corner and vice versa. If player in right-down corner, blue in right-up corner and vice versa.
///ONLY GUARDING AND CHANGING POSITION ACCORDING TO PLAYER POSITION
class EnemyBlueAI : public IEnemyAI
{
//Data members:
private:
    std::vector<std::string> nextMoveDirections;               //Stores enemy next move directions.

    std::vector<std::vector<RectComponents>>& refGridMatrix;   //Reference to Level->gridMatrix vector of vectors.

    Player&                  refPlayer;                        //Reference to Player class.
    Enemy&                   refEnemy;                         //Reference to blue enemy.

    unsigned short           currentLevel;                     //Current level. (changed for every level)

    sf::Vector2u             basePosition;                     //Enemy base position. (changed for every level)

    sf::Vector2u             guardPositionLeftDown;            //Enemy down-left guarding position(index).
    sf::Vector2u             guardPositionRightDown;           //Enemy down-right guarding position(index).
    sf::Vector2u             guardPositionLeftUp;              //Enemy up-left guarding position(index).
    sf::Vector2u             guardPositionRightUp;             //Enemy up-right guarding position(index).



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
    inline void normalStateAI(sf::Vector2f argSourcePosition,                  //Normal state enemy AI(attack and guarding).
                              sf::Vector2f argDestinationPosition);
    inline void frightenStateAI(sf::Vector2f argSourcePosition,                //Frighten state enemy AI(random movement).
                                sf::Vector2f argDestinationPosition);
    inline void deadStateAI(sf::Vector2f argSource,                            //Dead state enemy AI(return to enemy base).
                            sf::Vector2f argDestination);
//shortest path
    void shortestPathToTarget(sf::Vector2u       argSource,                    //Calculates shortest path to target(player) using BFS algorythm.
                              const sf::Vector2u argDestination);              //Arg 1: source tile matrix index,   Arg 2: destination(pacman) tile matrix index
//movement direction resolution
    void movementDirectionResolution(std::vector<unsigned short>& child,       //Direction movement resolution after shortestPathToTarget calculated.
                                     std::vector<unsigned short>& parent,      //Populates nextMoveDirections queue with movement directions.
                                     std::vector<std::string>&    direction,   //Used in shortestPathToTarget function.
                                     const unsigned short         argDestinationID);

//find guarding area
    sf::Vector2u findGuardingArea(const sf::Vector2u argPlayerGridIndex);       //According to players position in the matrix, sets the enemy movement to guarding area.

//guard directions
    void guardDirections(const sf::Vector2u argBluePosIndex);                   //Initializes nextMoveDirections vector with guard directions according to enemy current guarding area.
    void guardDirectionsLevelOne(const sf::Vector2u argBluePosIndex);           //Guard directions for level 1.
    void guardDirectionsLevelTwo(const sf::Vector2u argBluePosIndex);           //Guard directions for level 2.

//find occupied tile index
    const sf::Vector2u findOccupiedTileIndex(sf::Vector2f argEntityPosition);   //Finds tile in 2d grid array that is occupied by entity(player or enemy), and returns index of that tile in 2d array.
//reset visited tiles
    void resetVisitedTiles();                                                   //Resets visited tiles to not-visited after shortestPathToTarget function finishes. Used in executeAI function.


//Constructor-Destructor:
public:
    EnemyBlueAI(std::vector<std::vector<RectComponents>>& argGridMatrix, Player& argPlayer, Enemy& argBlueEnemy,
                const unsigned short argCurrentLevel, const sf::Vector2u argBasePosition);

    virtual ~EnemyBlueAI();
};

#endif // ENEMYBLUEAI_H
