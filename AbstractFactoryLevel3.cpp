#include "AbstractFactoryLevel3.h"

AbstractFactoryLevel3::AbstractFactoryLevel3()
{
    tag = 3;
}

AbstractFactoryLevel3::~AbstractFactoryLevel3()
{
}


///--------------------------------------------------------------------------  F U N C T I O N S  --------------------------------------------------------------------------------------------------

///Create
Level* AbstractFactoryLevel3::create(Assets& argAssets, Player& argPlayer)
{
    ///***********************  ADD HERE CODE FROM PREVIOUS ABSTRACT FACTORY LEVELS AND THEN CHANGE WHAT IS NEEDED TO BE CHANGED
    //create level
    Level* level = new Level();
    //set player position
    argPlayer.setPosition(sf::Vector2f(500,500));
    //create enemies
    Enemy enemyRed(argAssets.getEnemyRedTextures(), sf::Vector2f(500,100));
    level->getEnemies().push_back(enemyRed);
    Enemy enemyPink(argAssets.getEnemyPinkTextures(), sf::Vector2f(500,200));
    level->getEnemies().push_back(enemyPink);
    Enemy enemyBrown(argAssets.getEnemyBrownTextures(), sf::Vector2f(500,300));
    level->getEnemies().push_back(enemyBrown);
    Enemy enemyBlue(argAssets.getEnemyBlueTextures(), sf::Vector2f(500,400));
    level->getEnemies().push_back(enemyBlue);

    return level;
}








