#include "IEnemyAI.h"
#include "RectComponents.h"
#include "Level.h"
#include "Player.h"
#include "Enemy.h"
#include <queue>
#include <iostream>

#ifndef ENEMYPINKAI_H
#define ENEMYPINKAI_H


///Pink behaviour is: attack player 4 tiles in front of players current move direction, if tile not walkable or outside play area return to guard position
class EnemyPinkAI : public IEnemyAI
{
//Data members:
private:
    std::vector<std::string> nextMoveDirections;               //Stores enemy next move directions.

    std::vector<std::vector<RectComponents>>& refGridMatrix;   //Reference to Level->gridMatrix vector of vectors.

    unsigned short           currentLevel;                     //Current level. (changed for every level)

    Player&                  refPlayer;                        //Reference to Player class.
    Enemy&                   refEnemy;                         //Reference to Enemy class.

    sf::Vector2u             guardPosition;                    //Enemy default(scatter, guarding) position(index).
    sf::Vector2u             basePosition;                     //Enemy base position. (changed for every level)

    bool                     isAttack;                         //Current enemy mode: true-chase player, false-scatter(returning to guard position).


//Function members:
public:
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

//find 4th tile in front of target(player)
    sf::Vector2u find4thTileInFrontOfTarget(const sf::Vector2u argTarget);     //Takes pacman position and finds position 4 tiles in front of pacman(that are avalaible).
                                                                               //If that position not avalaible(tile not walkable or outside play area), return to guarding area.
//shortest path
    void shortestPathToTarget(sf::Vector2u       argSource,                    //Calculates shortest path to target(player) using BFS algorythm.
                              sf::Vector2u       argDestination);              //Arg 1: source tile matrix index,   Arg 2: destination(pacman) tile matrix index
//movement direction resolution
    void movementDirectionResolution(std::vector<unsigned short>& child,       //Direction movement resolution after shortestPathToTarget calculated.
                                     std::vector<unsigned short>& parent,      //Populates nextMoveDirections queue with movement directions.
                                     std::vector<std::string>&    direction,   //Used in shortestPathToTarget function.
                                     const unsigned short         argDestinationID);
//start directions
    void startDirections();                                                     //When enemy created, he gets directions(only left and right), so he can stay in enemy base for a given time
                                                                                //before he gets out and start his behaviuor.
//guarding positions
    void guardingDirections();                                                  //Fills nextMoveDirections vector with guarding directions when enemy on guard(scatter).
                                                                                //Left-up corner guard position(1,1).
    void guardDirectionsLevelOne();                                             //Guard directions for level 1.
    void guardDirectionsLevelTwo();                                             //Guard directions for level 2.

//find occupied tile index
    const sf::Vector2u findOccupiedTileIndex(sf::Vector2f argEntityPosition);   //Finds tile in 2d grid array that is occupied by entity(player or enemy), and returns index of that tile in 2d array.
//reset visited tiles
    void resetVisitedTiles();                                                   //Resets visited tiles to not-visited after shortestPathToTarget function finishes. Used in executeAI function.


//Constructor-Destructor:
public:
    EnemyPinkAI(std::vector<std::vector<RectComponents>>& argGridMatrix, Player& argPlayer, Enemy& argEnemy,
                const unsigned short argLevelNumber, const sf::Vector2u argGuardPosition, const sf::Vector2u argBasePosition);

    virtual ~EnemyPinkAI();
};

#endif // ENEMYPINKAI_H







