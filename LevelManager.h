#include "Assets.h"
#include "Player.h"
#include "Enemy.h"
#include "Level.h"
#include "IAbstractFactoryLevel.h"
#include "AbstractFactoryLevel1.h"
#include "AbstractFactoryLevel2.h"
#include "AbstractFactoryLevel3.h"

#ifndef LEVELMANAGER_H
#define LEVELMANAGER_H


class LevelManager
{
//Data members:
private:
    std::vector<IAbstractFactoryLevel*> levelFactories;   //Stores abstractFactoryLevel object, for every level one object. Used in nextLevel function.

    Assets&        refAssets;                  //Reference to assets.
    Player&        refPlayer;                  //Reference to player.
    Level*         ptrCurrLevel;               //Pointer to current level.

    unsigned short currentLevel;               //Current level number.


//Function members:
public:
    Level* getCurrentLevel()const;              //Getter for ptrCurrLevel.

    const unsigned short getCurrLevel()const;   //Getter for currentLevel.

public:
    void nextLevel();                           //Create next level.


//Constructor-Destructor:
public:
    LevelManager(Assets& argAssets, Player& argPlayer);
    virtual ~LevelManager();
};

#endif // LEVELMANAGER_H
