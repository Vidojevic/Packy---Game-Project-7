#include "IAbstractFactoryLevel.h"
#include "Level.h"
#include "Player.h"

#ifndef ABSTRACTFACTORYLEVEL3_H
#define ABSTRACTFACTORYLEVEL3_H


class AbstractFactoryLevel3 : public IAbstractFactoryLevel
{
//Data members:
private:
    unsigned short tag;         //Tag: level number.


//Function members:
public:
    Level* create(Assets& argAssets, Player& argPlayer)override;


//Constructor-Destructor:
public:
    AbstractFactoryLevel3();
    virtual ~AbstractFactoryLevel3();
};

#endif // ABSTRACTFACTORYLEVEL3_H
