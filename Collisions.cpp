#include "Collisions.h"

Collisions::Collisions(Player& argPlayer, GameUI& argGameUI)
                       : refPlayer(argPlayer),
                         refGameUI(argGameUI)
{
}

Collisions::~Collisions()
{
}


///--------------------------------------------------------------------------  F U N C T I O N S  --------------------------------------------------------------------------------------------------

///IsCollision
inline const bool Collisions::isCollision(const sf::Vector2f& entityPosA, const sf::Vector2f& entityPosB)
{
    //Distance between objects
    sf::Vector2f distance;
    distance.x = abs (entityPosB.x - entityPosA.x);
    distance.y = abs (entityPosB.y - entityPosA.y);

    if (distance.x < 40 && distance.y < 40)
    {
        return true;
    }
    else
        ;

    return false;
}


///PlayerEnemyCollision
void Collisions::playerEnemyCollision(Level& argCurrentLevel)
{
    //enemies vector size
    unsigned short _vecSize = argCurrentLevel.getEnemies().size();

    for(unsigned short i=0; i < _vecSize; ++i)
    {
        //if collision happened between player and enemy
        if(isCollision(refPlayer.getPosition(), argCurrentLevel.getEnemy(i).getEnemySprt().getPosition()))
        {
            //if enemy in normal state, decrease player life, set player not alive, and return player to start position
            if(argCurrentLevel.getEnemy(i).getCurrentState() == "normal")
            {
                //decrease player lives by 1
                refPlayer.decreaseLives();
                //player not alive
                refPlayer.setIsAlive(false);
                //update user interface life sprites
                refGameUI.updateLives(refPlayer.getLives());

                return;
            }
            //if enemy in frighten(vulnerable) state, change enemy state to 'dead', and add score
            else if(argCurrentLevel.getEnemy(i).getCurrentState() == "frighten")
            {
                argCurrentLevel.getEnemy(i).changeState("dead");
                refPlayer.setScore(100);
            }
            else
                ;
        }
        else
            ;
    }
}


///PlayerCollectiblesCollision
void Collisions::playerCollectibles(Level& argCurrentLevel)
{
    //player position(tile) in grid matrix
    sf::Vector2u _playerTileIndex;
    _playerTileIndex.y = (unsigned short)(refPlayer.getPosition().x-485) / 50;
    _playerTileIndex.x = (unsigned short)(refPlayer.getPosition().y-40)  / 50;

    //if collectible on tile where player stands is not collected, collect
    if(argCurrentLevel.getGridMatrixElement(_playerTileIndex.x, _playerTileIndex.y).isCollected == false)
    {
        //set collectible to collected(it will not be rendered anymore)
        argCurrentLevel.getGridMatrixElement(_playerTileIndex.x, _playerTileIndex.y).isCollected = true;
        //score + 10
        refPlayer.setScore(10);

        //if collectible 'frighten' type, enemies in frighten(vulnerable) mode, except enemies that are currently in dead state
        if(argCurrentLevel.getGridMatrixElement(_playerTileIndex.x, _playerTileIndex.y).isFrightColl)
        {
            //score + 40
            refPlayer.setScore(40);

            unsigned short _vecSize = argCurrentLevel.getEnemies().size();
            for(unsigned short i=0; i < _vecSize; ++i)
            {
                //if enemy currently in dead state, skip
                if(argCurrentLevel.getEnemy(i).getCurrentState() == "dead")
                {
                    ;
                }
                //else, enemy in frighten(vulnerable) state
                else
                {
                    //change enemy state to frighten(vulnerable)
                    argCurrentLevel.getEnemy(i).changeState("frighten");
                }
            }
        }
        else
            ;

        //reduce collectiblesTotal by 1(eaten by player)
        argCurrentLevel.decrementCollectiblesTotal();
        //update user interface score
        refGameUI.updateScore(refPlayer.getScore());
    }
    else
        ;
}











