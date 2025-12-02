#include "LevelManager.h"

LevelManager::LevelManager(Assets& argAssets, Player& argPlayer)
                           : refAssets(argAssets),
                             refPlayer(argPlayer)
{
    levelFactories.reserve(2);

    ptrCurrLevel = nullptr;
    currentLevel = 0;

    //levelFactories init(factory for level 1 and level 2)
    levelFactories.emplace_back(new AbstractFactoryLevel1());
    levelFactories.emplace_back(new AbstractFactoryLevel2());
}

LevelManager::~LevelManager()
{
    //levelFactories
    if(!levelFactories.empty())
    {
        for(IAbstractFactoryLevel*& i: levelFactories)
        {
            delete i;
            i = nullptr;
        }
    }
    else
        ;
    levelFactories.clear();

    //ptrCurrLevel
    if(ptrCurrLevel != nullptr)
    {
        delete ptrCurrLevel;
        ptrCurrLevel = nullptr;
    }
    else
        ;
}


///--------------------------------------------------------------------------  F U N C T I O N S  --------------------------------------------------------------------------------------------------

//GetCurrentLevel
Level* LevelManager::getCurrentLevel()const
{
    return this->ptrCurrLevel;
}

//GetCurrLevel
const unsigned short LevelManager::getCurrLevel()const
{
    return this->currentLevel;
}


///NextLevel
void LevelManager::nextLevel()
{
    //restart player
    refPlayer.restart();

    //if level pointer has object(level), delete object(level)
    if(ptrCurrLevel != nullptr)
    {
        delete ptrCurrLevel;
        ptrCurrLevel = nullptr;

        //player level pointer reset
        refPlayer.ptrLevel = nullptr;
    }
    else
        ;

    //increment level number
    ++currentLevel;
    //create new level according to currentLevel value
    for(IAbstractFactoryLevel*& i: levelFactories)
    {
        if(currentLevel == i->getTag())
        {
            //create new level, and assign to level pointer
            ptrCurrLevel = &(*i->create(refAssets, refPlayer));
        }
        else
            ;
    }

}
















