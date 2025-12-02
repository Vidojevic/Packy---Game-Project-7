#include "Level.h"
#include "Assets.h"
#include "Player.h"

#ifndef IABSTRACTFACTORYLEVEL_H
#define IABSTRACTFACTORYLEVEL_H


class IAbstractFactoryLevel
{
public:
    virtual const unsigned short getTag()const = 0;                        //Getter for tag(level number).

    virtual Level* create(Assets& argAssets, Player& argPlayer) = 0;       //Create level.


public:
    IAbstractFactoryLevel() {};
    virtual ~IAbstractFactoryLevel() {};
};

#endif // IABSTRACTFACTORYLEVEL_H
