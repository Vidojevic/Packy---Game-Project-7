#include "Assets.h"

Assets::Assets()
{
    playerTexture.reserve(1);
    enemyRedTexture.reserve(1);
    enemyPinkTexture.reserve(1);
    enemyBrownTexture.reserve(1);
    enemyBlueTexture.reserve(1);
    levelTextures.reserve(3);
    collectibleTextures.reserve(2);

    //playerTexture initialization
    for(unsigned short i=0; i < 1; ++i)
    {
        std::string fileName = ("assets/playerTexture/texture" + std::to_string(i) + ".png");    // Converting number into string.
        playerTexture.emplace_back(new sf::Texture);
        playerTexture[i]->loadFromFile(fileName);
    }
    //enemyRedTexture initialization
    for(unsigned short i=0; i < 1; ++i)
    {
        std::string fileName = ("assets/enemyRedTexture/texture" + std::to_string(i) + ".png");    // Converting number into string.
        enemyRedTexture.emplace_back(new sf::Texture);
        enemyRedTexture[i]->loadFromFile(fileName);
    }
    //enemyPinkTexture initialization
    for(unsigned short i=0; i < 1; ++i)
    {
        std::string fileName = ("assets/enemyPinkTexture/texture" + std::to_string(i) + ".png");    // Converting number into string.
        enemyPinkTexture.emplace_back(new sf::Texture);
        enemyPinkTexture[i]->loadFromFile(fileName);
    }
    //enemyBrownTexture initialization
    for(unsigned short i=0; i < 1; ++i)
    {
        std::string fileName = ("assets/enemyBrownTexture/texture" + std::to_string(i) + ".png");    // Converting number into string.
        enemyBrownTexture.emplace_back(new sf::Texture);
        enemyBrownTexture[i]->loadFromFile(fileName);
    }
    //enemyBlueTexture initialization
    for(unsigned short i=0; i < 1; ++i)
    {
        std::string fileName = ("assets/enemyBlueTexture/texture" + std::to_string(i) + ".png");    // Converting number into string.
        enemyBlueTexture.emplace_back(new sf::Texture);
        enemyBlueTexture[i]->loadFromFile(fileName);
    }

    //levelTextures initialization
    for(unsigned short i=0; i < 2; ++i)
    {
        std::string fileName = ("assets/levels/level" + std::to_string(i) + ".png");    // Converting number into string.
        levelTextures.emplace_back(new sf::Texture);
        levelTextures[i]->loadFromFile(fileName);
    }

    //collectibleTextures initialization
    for(unsigned short i=0; i < 2; ++i)
    {
        std::string fileName = ("assets/levels/collectible" + std::to_string(i) + ".png");    // Converting number into string.
        collectibleTextures.emplace_back(new sf::Texture);
        collectibleTextures[i]->loadFromFile(fileName);
    }
}

Assets::~Assets()
{
  //playerTexture
    for(sf::Texture*& i: playerTexture)
    {
        delete i;
        i = nullptr;
    }
    playerTexture.clear();
  //enemyRedTexture
    for(sf::Texture*& i: enemyRedTexture)
    {
        delete i;
        i = nullptr;
    }
    enemyRedTexture.clear();
  //enemyPinkTexture
    for(sf::Texture*& i: enemyPinkTexture)
    {
        delete i;
        i = nullptr;
    }
    enemyPinkTexture.clear();
  //enemyBrownTexture
    for(sf::Texture*& i: enemyBrownTexture)
    {
        delete i;
        i = nullptr;
    }
    enemyBrownTexture.clear();
  //enemyBlueTexture
    for(sf::Texture*& i: enemyBlueTexture)
    {
        delete i;
        i = nullptr;
    }
    enemyBlueTexture.clear();
  //levelTextures
    for(sf::Texture*& i: levelTextures)
    {
        delete i;
        i = nullptr;
    }
    levelTextures.clear();
  //collectibleTextures
    for(sf::Texture*& i: collectibleTextures)
    {
        delete i;
        i = nullptr;
    }
    collectibleTextures.clear();
}


///--------------------------------------------------------------------------  F U N C T I O N S  --------------------------------------------------------------------------------------------------

//GetPlayerTextures
std::vector<sf::Texture*>& Assets::getPlayerTextures()
{
    return this->playerTexture;
}

//GetEnemyRedTextures
std::vector<sf::Texture*>& Assets::getEnemyRedTextures()
{
    return this->enemyRedTexture;
}

//GetEnemyPinkTextures
std::vector<sf::Texture*>& Assets::getEnemyPinkTextures()
{
    return this->enemyPinkTexture;
}

//GetEnemyBrownTextures
std::vector<sf::Texture*>& Assets::getEnemyBrownTextures()
{
    return this->enemyBrownTexture;
}

//GetEnemyBlueTextures
std::vector<sf::Texture*>& Assets::getEnemyBlueTextures()
{
    return this->enemyBlueTexture;
}


//GetPlayerTexture
sf::Texture* Assets::getPlayerTexture(const unsigned short argIndex)
{
    return this->playerTexture[argIndex];
}

//GetEnemyRedTexture
sf::Texture* Assets::getEnemyRedTexture(const unsigned short argIndex)
{
    return this->enemyRedTexture[argIndex];
}

//GetEnemyPinkTexture
sf::Texture* Assets::getEnemyPinkTexture(const unsigned short argIndex)
{
    return this->enemyPinkTexture[argIndex];
}

//GetEnemyBrownTexture
sf::Texture* Assets::getEnemyBrownTexture(const unsigned short argIndex)
{
    return this->enemyBrownTexture[argIndex];
}

//GetEnemyBlueTexture
sf::Texture* Assets::getEnemyBlueTexture(const unsigned short argIndex)
{
    return this->enemyBlueTexture[argIndex];
}

//GetLevelTexture
sf::Texture* Assets::getLevelTexture(const unsigned short argIndex)
{
    return this->levelTextures[argIndex];
}

//GetNormalCollectibleTexture
sf::Texture* Assets::getNormalCollectibleTexture()
{
    return this->collectibleTextures[0];
}

//GetFrightenCollectibleTexture
sf::Texture* Assets::getFrightenCollectibleTexture()
{
    return this->collectibleTextures[1];
}
























