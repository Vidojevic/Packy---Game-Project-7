#include "IAbstractFactoryLevel.h"
#include "Level.h"
#include "Player.h"
#include "IEnemyAI.h"
#include "EnemyRedAI.h"
#include "EnemyPinkAI.h"
#include "EnemyBlueAI.h"
#include "EnemyBrownAI.h"

#ifndef ABSTRACTFACTORYLEVEL2_H
#define ABSTRACTFACTORYLEVEL2_H


class AbstractFactoryLevel2 : public IAbstractFactoryLevel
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
    AbstractFactoryLevel2();
    virtual ~AbstractFactoryLevel2();
};

#endif // ABSTRACTFACTORYLEVEL2_H
