#include <SFML/System/Vector2.hpp>
#include <cstdlib> // For integer abs()
#include "Level.h"
#include "Player.h"
#include "RectComponents.h"
#include "LevelManager.h"
#include <iostream>

#ifndef COLLISIONS_H
#define COLLISIONS_H


class Collisions
{
//Data members:
private:
    Player&       refPlayer;         //Reference to Player class.
    GameUI&       refGameUI;         //Reference to Game->gameUI. Used to update UI with score and lives.


//Function members:
public:
    inline const bool isCollision(const sf::Vector2f& entityPosA,       //If collision happened, this true.
                                  const sf::Vector2f& entityPosB);

    void playerEnemyCollision(Level& argCurrentLevel);                  //If player-enemy collision happened, resolve.

    void playerCollectibles(Level& argCurrentLevel);                    //If player-collectibles collision happened, resolve. ITS NOT A COLLISION FUNCTION, i noticed that too late so this function
                                                                        //remains in this class.



//Constructor-Destructor:
public:
    Collisions(Player& argPlayer, GameUI& argGameUI);

    virtual ~Collisions();
};

#endif // COLLISIONS_H
