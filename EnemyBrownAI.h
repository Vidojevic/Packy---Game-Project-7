#include "IEnemyAI.h"
#include "RectComponents.h"
#include "Level.h"
#include "Player.h"
#include "Enemy.h"
#include <queue>
#include <iostream>

#ifndef ENEMYBROWNAI_H
#define ENEMYBROWNAI_H


///Brown enemy behaviour: attacks(folows) until it is at 4 tile distance from player, then flees in appropriate corner depending on his(enemy) current position
///he(enemy is) at this moment. When corner reached, goes in attack mode again.
class EnemyBrownAI : public IEnemyAI
{
//Data members:
private:
    std::vector<std::string> nextMoveDirections;               //Stores enemy next move directions.

    std::vector<std::vector<RectComponents>>& refGridMatrix;   //Reference to Level->gridMatrix vector of vectors.

    Player&                  refPlayer;                        //Reference to Player class.
    Enemy&                   refBrownEnemy;                    //Refrence to this enemy(brown enemy).

    unsigned short           currentLevel;                     //Current level. (changed for every level)

    sf::Vector2u             basePosition;                     //Enemy base position. (changed for every level)

    bool                     isFleeMode;                       //If enemy in flee mode, this true.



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
                              sf::Vector2u       argDestination);              //Arg 1: source tile matrix index,   Arg 2: destination(pacman) tile matrix index
//movement direction resolution
    void movementDirectionResolution(std::vector<unsigned short>& child,       //Direction movement resolution after shortestPathToTarget calculated.
                                     std::vector<unsigned short>& parent,      //Populates nextMoveDirections queue with movement directions.
                                     std::vector<std::string>&    direction,   //Used in shortestPathToTarget function.
                                     const unsigned short         argDestinationID);
//start directions
    void startDirections();                                                     //When enemy created, he gets directions(only left and right), so he can stay in enemy base for a given time
                                                                                //before he gets out and start his behaviuor.
//find occupied tile index
    const sf::Vector2u findOccupiedTileIndex(sf::Vector2f argEntityPosition);   //Finds tile in 2d grid array that is occupied by entity(player or enemy), and returns index of that tile in 2d array.
//reset vidited tiles
    void resetVisitedTiles();                                                  //Resets visited tiles to not-visited after shortestPathToTarget function finishes. Used in executeAI function.
//check distance
    const bool checkDistance();                                                //Check distance between current enemy and player position. If distance 4 tiles(200pxl) or less, return true.
//flee path
    void fleePath(sf::Vector2u argSource, sf::Vector2u& argDestination);       //If enemy in flee mode, this function resolves in which corner enemy goes depending on the enemy current position.
                                                                               //Used in changeDirection function.

//Constructor-Destructor:
public:
    EnemyBrownAI(std::vector<std::vector<RectComponents>>& argGridMatrix, Player& argPlayer, Enemy& argBrownEnemy,
                 const unsigned short argCurrentLevel, const sf::Vector2u argBasePosition);

    virtual ~EnemyBrownAI();
};

#endif // ENEMYBROWNAI_H
