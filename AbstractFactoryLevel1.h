#include "IAbstractFactoryLevel.h"
#include "Level.h"
#include "Player.h"
#include "IEnemyAI.h"
#include "EnemyRedAI.h"
#include "EnemyPinkAI.h"
#include "EnemyBlueAI.h"
#include "EnemyBrownAI.h"

#ifndef ABSTRACTFACTORYLEVEL1_H
#define ABSTRACTFACTORYLEVEL1_H


class AbstractFactoryLevel1 : public IAbstractFactoryLevel
{
//Data members:
private:
    unsigned short tag;         //Tag: level number.


//Function members:
public:
    const unsigned short getTag()const override;                     //Getter for tag.

public:
    Level* create(Assets& argAssets, Player& argPlayer)override;     //Create level.


//Constructor-Destructor:
public:
    AbstractFactoryLevel1();
    virtual ~AbstractFactoryLevel1();
};

#endif // ABSTRACTFACTORYLEVEL1_H
