#include <SFML/Graphics.hpp>
#include "Level.h"
#include "GameUI.h"

#ifndef PLAYER_H
#define PLAYER_H


class Player
{
//Data members:
private:
    std::vector<sf::Texture*>& refPlayerTexture;   //Reference to player movement texture.
public:
    Level*                     ptrLevel;           //Pointer to Level. Used in updateCurrDirection function to check if tile in gridMatrix is walkable.
private:
    sf::Sprite                 playerSprt;         //Player sprite.
    std::string                currDirection;      //Current movement direction: "iddle"-no movement, "left"-move left, "right"-move right, "down"-move down, "up"-move up.
    std::string                nextDirection;      //Direction that will be applied to currDirection when player position is in middle of tile. Updated in Game->keyboardInput function.

    sf::Vector2f               position;           //Current player position.
    sf::Vector2f               startPosition;      //Player start position(when life lost, player returns to start position).

    unsigned short             speed;              //Current movement speed.
    unsigned short             score;              //Player score.
    unsigned short             lives;              //Player remaining lives.
    unsigned short             currSprite;         //Used to change sprite, simulating animation. Used in move function. states: 0, 1 or 2.
    unsigned short             frameCnt;           //Used to slow down animation. Used in frameCounter function.

    bool                       isAlive;            //Is player alive.

//Function members:
public:
    sf::Sprite&  getPlayerSprt();                                   //Getter for playerSprt.
    std::string  getCurrDirection()const;                           //Getter for currDirection.
    void         setCurrDirection(const std::string argDirection);  //Setter for direction.
    void         setNextDirection(const std::string argDirection);  //Setter for direction.
    sf::Vector2f getPosition()const;                                //Getter for position.
    void         setPosition(const sf::Vector2f argPosition);       //Setter for position.
    unsigned short getScore()const;                                 //Getter for score.
    void           setScore(const unsigned short argPoints);        //Setter for score.
    unsigned short getLives()const;                                 //Getter for lives.
    void           setLives(const unsigned short argLives);         //Setter for lives.
    void           decreaseLives();                                 //Decreases lives by 1 when life lost.
    unsigned short getFrameCounter()const;                          //Getter for frameCnt;
    bool           getIsAlive()const;                               //Getter for isAlive.
    void           setIsAlive(const bool argState);                 //Setetr for isAlive.

public:
    void move(sf::Time& argDeltaTime);             //Move player according to current direction. Delta time is not used, its turned off!!!
private:
    void animation();                              //Sprite animation.

    void updateCurrDirection();                    //Updates currDirection with nextDirection when player position in middle of tile.

    void teleportTiles();                          //If player on teleport tiles, teleport player on opposite side of the map.

    const sf::Vector2u findOccupiedTileIndex(sf::Vector2f argEntityPosition);   //Finds tile in 2d grid array that is occupied by entity(player), and returns index of that tile in 2d array.
public:
    void restart();                                //Restarts some player values to default when live lost(direction, position, nextSprite, isAlive..).

    void update(sf::Time& argDeltaTime);           //Updates player position and updates animation using frame counter to slow down animation. Delta time is not used, its turned off!!!

private:
    void frameCounter();                           //Used to slow down animation. Used in update function.


//Constructor-Destructor:
public:
    Player(std::vector<sf::Texture*>& argPlayerTexture);

    virtual ~Player();
};

#endif // PLAYER_H
