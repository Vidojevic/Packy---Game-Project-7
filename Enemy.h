#include <SFML/Graphics.hpp>
#include "IEnemyAI.h"
#include <iostream>

#ifndef ENEMY_H
#define ENEMY_H


class Enemy
{
//Data members:
private:
    std::vector<sf::Texture*>& refEnemyTextures;   //Enemy texture sprite sheet.

    IEnemyAI*                  enemyAI;            //Enemy AI aggregation. Initialized in AbstractFactoryLevel classes.

    sf::Sprite                 enemySprt;          //Player sprite.
    std::string                direction;          //Current movement direction: "left"-move left, "right"-move right, "down"-move down, "up"-move up.
    sf::Vector2f               position;           //Current enemy position.
    sf::Vector2f               startPosition;      //Enemy start position(when life lost, enemy returns to start position).
    std::string                currentState;       //Current enemy state(normal, vulnerable, dead).

    unsigned short             speed;              //Current movement speed.
    unsigned short             currSprite;         //Used to change sprite, simulating animation. Used in move function. states: 0, 1 or 2.
    unsigned short             frameCnt;           //Used to slow down animation. Used in frameCounter function.
    unsigned short             stateDurationCnt;   //Used to count time for vulnerable state duration.

    bool                       isAlive;            //Is enemy alive state.
    bool                       isVulnerable;       //Is enemy in frighten(vulnerable) state.


//Function members:
public:
    sf::Sprite&  getEnemySprt();                                   //Getter for enemySprt.
    IEnemyAI*&   getEnemyAI();                                     //Getter for enemyAI pointer.
    sf::Vector2f getPosition()const;                               //Getter for position.
    void         setPosition(const sf::Vector2f argPosition);      //Setter for position.
    void         setDirection(const std::string argDirection);     //Setter for direction.
    std::string  getCurrentState()const;                           //Getter for currentState.
    void         setCurrentState(const bool argState);             //Setter for currentState.
    void         setFrameCnt(const unsigned short argValue);       //Getter for frameCnt.
    const bool   getIsAlive()const;                                //Getter for isAlive.
    void         setIsAlive(const bool argState);                  //Setter for isAlive
    const bool   getIsVulnerable()const;                           //Getter for isVulnerable.
    void         setIsVulnerable(const bool argState);             //Setter for isVulenrable.

    void         clearNextMoveDirections();                        //Clears nextMoveDirections vector in enemyAI class.

private:
    void move(sf::Time& argDeltaTime);             //Move enenmy according to current direction.

    void moveAnimation();                          //Sprite movement animation.
    void vulnerableAnimation();                    //Sprite vulnerable animation.
    void transitionAnimation();                    //Transition from vulnerable state to normal state.
    void deathAnimation();                         //Sprite death animation(eyes).

public:
    void restart();                                //When player loose life, restart enemy(return to start position, state, speed..). Used in Game->messageGetReady to restart enemies.

    void changeState(const std::string argState);    //Changes enemy state(normal, frighten, dead).
    void adjustPosToSpeed(unsigned short argSpeed);  //When enemy move speed is changed, this function adjusts enemy position so the position can hit the middle of a tile regardless of speed change.

    void update(sf::Time& argDeltaTime);           //Updates enemy position and updates animation using frame counter to slow down animation.

private:
    void frameCounter();                           //Used to slow down animation. Used in update function.



//Constructor-Destructor:
public:
    Enemy(std::vector<sf::Texture*>& argEnemyTextures,
          sf::Vector2f               argPosition);

    virtual ~Enemy();
};

#endif // ENEMY_H
