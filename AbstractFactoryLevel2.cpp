#include "AbstractFactoryLevel2.h"

AbstractFactoryLevel2::AbstractFactoryLevel2()
{
    tag = 2;
}

AbstractFactoryLevel2::~AbstractFactoryLevel2()
{
}


///--------------------------------------------------------------------------  F U N C T I O N S  --------------------------------------------------------------------------------------------------

//GetTag
const unsigned short AbstractFactoryLevel2::getTag()const
{
    return this->tag;
}


///Create
Level* AbstractFactoryLevel2::create(Assets& argAssets, Player& argPlayer)
{
  //level
    //create level
    Level* level = new Level();
    //set level map sprite
    level->createLevelMap(argAssets.getLevelTexture(1), sf::Vector2f(485,40));
    //create level map grid(2d array)
    level->createLevelMapGrid();
    //initialize level map grid elements with isWalkable booleans(load from file)
    level->loadWalkableTiles("assets/levels/walkableTilesLevel2.txt");
    //set collectibles
    level->setCollectibles(argAssets, sf::Vector2u(16,3), sf::Vector2u(16,15), sf::Vector2u(5,4), sf::Vector2u(5,14), sf::Vector2u(11,9), sf::Vector2u(18,8));
  //player
    //set player position
    argPlayer.setPosition(sf::Vector2f(960,215));
    argPlayer.getPlayerSprt().setPosition(960,865);
    //set pointer to current level
    argPlayer.ptrLevel = &(*level);
  //create enemies
  //enemy Red
    Enemy enemyRed(argAssets.getEnemyRedTextures(), sf::Vector2f(960,965));
    level->getEnemies().push_back(enemyRed);
    //create and add appropriate enemyAI to enemy
    level->getEnemies().back().getEnemyAI() = new EnemyRedAI(level->getGridMatrix(), level->getEnemies().back(), 2, 75, sf::Vector2u(11,9), sf::Vector2u(18,9));
  //enemy Pink
    Enemy enemyPink(argAssets.getEnemyPinkTextures(), sf::Vector2f(910,965));
    level->getEnemies().push_back(enemyPink);
    //create and add appropriate enemyAI to enemy
    level->getEnemies().back().getEnemyAI() = new EnemyPinkAI(level->getGridMatrix(), argPlayer, level->getEnemies().back(), 2, sf::Vector2u(3,9), sf::Vector2u(18,9));
  //enemy Brown
    Enemy enemyBrown(argAssets.getEnemyBrownTextures(), sf::Vector2f(1010,965));
    level->getEnemies().push_back(enemyBrown);
    //create and add appropriate enemyAI to enemy
    level->getEnemies().back().getEnemyAI() = new EnemyBrownAI(level->getGridMatrix(), argPlayer, level->getEnemies().back(), 2, sf::Vector2u(18,9));
  //Enemy Blue
    Enemy enemyBlue(argAssets.getEnemyBlueTextures(), sf::Vector2f(960,865));
    level->getEnemies().push_back(enemyBlue);
    //create and add appropriate enemyAI to enemy
    level->getEnemies().back().getEnemyAI() = new EnemyBlueAI(level->getGridMatrix(), argPlayer, level->getEnemies().back(), 2, sf::Vector2u(18,9));

    return level;
}








