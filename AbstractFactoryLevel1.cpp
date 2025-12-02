#include "AbstractFactoryLevel1.h"

AbstractFactoryLevel1::AbstractFactoryLevel1()
{
    tag = 1;
}

AbstractFactoryLevel1::~AbstractFactoryLevel1()
{
}


///--------------------------------------------------------------------------  F U N C T I O N S  --------------------------------------------------------------------------------------------------

//GetTag
const unsigned short AbstractFactoryLevel1::getTag()const
{
    return this->tag;
}


///Create
Level* AbstractFactoryLevel1::create(Assets& argAssets, Player& argPlayer)
{
  //level
    //create level
    Level* level = new Level();
    //set level map sprite
    level->createLevelMap(argAssets.getLevelTexture(0), sf::Vector2f(485,40));
    //create level map grid(2d array)
    level->createLevelMapGrid();
    //initialize level map grid elements with isWalkable booleans(load from file)
    level->loadWalkableTiles("assets/levels/walkableTilesLevel1.txt");
    //set collectibles
    level->setCollectibles(argAssets, sf::Vector2u(3,1), sf::Vector2u(18,1), sf::Vector2u(18,17), sf::Vector2u(3,17), sf::Vector2u(12,9), sf::Vector2u(10,8));
  //player
    //set player position
    argPlayer.setPosition(sf::Vector2f(960,865));
    argPlayer.getPlayerSprt().setPosition(960,865);
    //set pointer to current level
    argPlayer.ptrLevel = &(*level);
  //create enemies
  //enemy Red
    Enemy enemyRed(argAssets.getEnemyRedTextures(), sf::Vector2f(960,565));
    level->getEnemies().push_back(enemyRed);
    //create and add appropriate enemyAI to enemy
    level->getEnemies().back().getEnemyAI() = new EnemyRedAI(level->getGridMatrix(), level->getEnemies().back(), 1, 50, sf::Vector2u(1,17), sf::Vector2u(10,9));
  //enemy Pink
    Enemy enemyPink(argAssets.getEnemyPinkTextures(), sf::Vector2f(910,565));
    level->getEnemies().push_back(enemyPink);
    //create and add appropriate enemyAI to enemy
    level->getEnemies().back().getEnemyAI() = new EnemyPinkAI(level->getGridMatrix(), argPlayer, level->getEnemies().back(), 1, sf::Vector2u(1,1), sf::Vector2u(10,9));
  //enemy Brown
    Enemy enemyBrown(argAssets.getEnemyBrownTextures(), sf::Vector2f(1010,565));
    level->getEnemies().push_back(enemyBrown);
    //create and add appropriate enemyAI to enemy
    level->getEnemies().back().getEnemyAI() = new EnemyBrownAI(level->getGridMatrix(), argPlayer, level->getEnemies().back(), 1, sf::Vector2u(10,9));
  //Enemy Blue
    Enemy enemyBlue(argAssets.getEnemyBlueTextures(), sf::Vector2f(960,465));
    level->getEnemies().push_back(enemyBlue);
    //create and add appropriate enemyAI to enemy
    level->getEnemies().back().getEnemyAI() = new EnemyBlueAI(level->getGridMatrix(), argPlayer, level->getEnemies().back(), 1, sf::Vector2u(10,9));

    return level;
}
