#include "Level.h"

Level::Level()
{
    //gridMatrix init
    gridMatrix.reserve(20);
    unsigned short _rectComponentID = 0;
    for(unsigned short i=0; i < 20; ++i)
    {
        gridMatrix.emplace_back();        //add new vector
        gridMatrix.back().reserve(19);    //reserve memory for that vector

        for(unsigned short j=0; j < 19; ++j)
        {
            gridMatrix.back().emplace_back(RectComponents());    //add elements to new vector
            gridMatrix.back()[j].id = _rectComponentID;          //assign rect component ID.
            ++_rectComponentID;
        }
    }
    enemies.reserve(4);

    collectiblesTotal = 0;
}

Level::~Level()
{
}


///--------------------------------------------------------------------------  F U N C T I O N S  --------------------------------------------------------------------------------------------------

//GetGridMatrix
std::vector<std::vector<RectComponents>>& Level::getGridMatrix()
{
    return this->gridMatrix;
}

//getGridMatrixElement
RectComponents& Level::getGridMatrixElement(const unsigned short argIndexX, const unsigned short argIndexY)
{
    return this->gridMatrix[argIndexX][argIndexY];
}

//GetEnemies
std::vector<Enemy>& Level::getEnemies()
{
    return this->enemies;
}
//GetEnemy
Enemy& Level::getEnemy(const unsigned short argIndex)
{
    return this->enemies[argIndex];
}

//GetCollectiblesTotal
const unsigned short Level::getCollectiblesTotal()const
{
    return this->collectiblesTotal;
}


///CreateLevelMap
void Level::createLevelMap(sf::Texture* argTexture, sf::Vector2f argPosition)
{
    levelMap.setTexture(*argTexture);
    levelMap.setPosition(argPosition);
}


///CreateLevelMapGrid
void Level::createLevelMapGrid()
{
    unsigned short _xGridSize = 19;
    unsigned short _yGridSize = 20;
    sf::Vector2f   _gridPos   = levelMap.getPosition();

    for(unsigned short i=0; i < _yGridSize; ++i)
    {
        for(unsigned short j=0; j < _xGridSize; ++j)
        {
            //grid rect
            gridMatrix[i][j].rect.setPosition(_gridPos.x + (j*50), _gridPos.y + (i*50));
            gridMatrix[i][j].rect.setFillColor(sf::Color::Transparent);
            //rect outline color in green(for development purposes)
            /*gridMatrix[i][j].rect.setOutlineColor(sf::Color::Green);
            gridMatrix[i][j].rect.setOutlineThickness(1);*/
        }
    }
}


///LoadWalkableTiles
void Level::loadWalkableTiles(std::string argFilePath)
{
    // Open the file for reading
    std::ifstream inFile(argFilePath);

    //initialize walkable value(0:not-walkable, 1:walkable) in gridMatrix
    unsigned short _xGridSize = 19;
    unsigned short _yGridSize = 20;

    for(unsigned short i=0; i < _yGridSize; ++i)
    {
        for(unsigned short j=0; j < _xGridSize; ++j)
        {
            unsigned short value;
            inFile >> value;
            gridMatrix[i][j].walkable = static_cast<unsigned short>(value);
        }
    }

    // Close the file
    inFile.close();

    /*///Non-walkable tiles are colored in green(for development purposes)
    for(unsigned short i=0; i < _yGridSize; ++i)
    {
        for(unsigned short j=0; j < _xGridSize; ++j)
        {
           if(!gridMatrix[i][j].walkable)
           {
               gridMatrix[i][j].rect.setFillColor(sf::Color::Green);
           }
        }
    }*/
}


///SetCollectibles
void Level::setCollectibles(Assets& argAssets, const sf::Vector2u argFrightenCollPos1, const sf::Vector2u argFrightenCollPos2, const sf::Vector2u argFrightenCollPos3,
                                               const sf::Vector2u argFrightenCollPos4, const sf::Vector2u argFrightenCollPos5,
                                               const sf::Vector2u argCollectibleRemoverStartIndex)
{
    //set collectibles of normal type on all walkable tiles
    setNormalCollectibles(argAssets);

    //set 5 collectibles of frighten type
    setFrightenCollectibles(argAssets, argFrightenCollPos1, argFrightenCollPos2, argFrightenCollPos3, argFrightenCollPos4, argFrightenCollPos5);

    //remove collectibles from enemy base
    collectiblesRemover(argCollectibleRemoverStartIndex);
    //reduce collectiblesTotal by 4(4 collectibles are removed from enemy base)
    collectiblesTotal -= 4;
}


///SetNormalCollectibles
void Level::setNormalCollectibles(Assets& argAssets)
{
    unsigned short _xGridSize = 19;
    unsigned short _yGridSize = 20;

    //set normal collectible if tile walkable
    for(unsigned short i=0; i < _yGridSize; ++i)
    {
        for(unsigned short j=0; j < _xGridSize; ++j)
        {
            if(gridMatrix[i][j].walkable == 1)
            {
                gridMatrix[i][j].collectible.setTexture(*argAssets.getNormalCollectibleTexture());
                gridMatrix[i][j].collectible.setPosition(gridMatrix[i][j].rect.getPosition().x + 22, gridMatrix[i][j].rect.getPosition().y + 22);

                ++collectiblesTotal;
            }
            else
                ;
        }
    }
}


///SetFrightenCollectibles
void Level::setFrightenCollectibles(Assets& argAssets, const sf::Vector2u argPos1, const sf::Vector2u argPos2, const sf::Vector2u argPos3,
                                                       const sf::Vector2u argPos4, const sf::Vector2u argPos5)
{
    //set frighten collectibles
    //1st
    gridMatrix[argPos1.x][argPos1.y].isFrightColl = true;          //is frighten collectible
    gridMatrix[argPos1.x][argPos1.y].collectible.setTexture(*argAssets.getFrightenCollectibleTexture(), true);      //arg 'true' resets sprite size
    gridMatrix[argPos1.x][argPos1.y].collectible.setPosition(gridMatrix[argPos1.x][argPos1.y].rect.getPosition().x + 18, gridMatrix[argPos1.x][argPos1.y].rect.getPosition().y + 18);    //set sprite position
    //2nd
    gridMatrix[argPos2.x][argPos2.y].isFrightColl = true;
    gridMatrix[argPos2.x][argPos2.y].collectible.setTexture(*argAssets.getFrightenCollectibleTexture(), true);
    gridMatrix[argPos2.x][argPos2.y].collectible.setPosition(gridMatrix[argPos2.x][argPos2.y].rect.getPosition().x + 18, gridMatrix[argPos2.x][argPos2.y].rect.getPosition().y + 18);
    //3rd
    gridMatrix[argPos3.x][argPos3.y].isFrightColl = true;
    gridMatrix[argPos3.x][argPos3.y].collectible.setTexture(*argAssets.getFrightenCollectibleTexture(), true);
    gridMatrix[argPos3.x][argPos3.y].collectible.setPosition(gridMatrix[argPos3.x][argPos3.y].rect.getPosition().x + 18, gridMatrix[argPos3.x][argPos3.y].rect.getPosition().y + 18);
    //4th
    gridMatrix[argPos4.x][argPos4.y].isFrightColl = true;
    gridMatrix[argPos4.x][argPos4.y].collectible.setTexture(*argAssets.getFrightenCollectibleTexture(), true);
    gridMatrix[argPos4.x][argPos4.y].collectible.setPosition(gridMatrix[argPos4.x][argPos4.y].rect.getPosition().x + 18, gridMatrix[argPos4.x][argPos4.y].rect.getPosition().y + 18);
    //5th
    gridMatrix[argPos5.x][argPos5.y].isFrightColl = true;
    gridMatrix[argPos5.x][argPos5.y].collectible.setTexture(*argAssets.getFrightenCollectibleTexture(), true);
    gridMatrix[argPos5.x][argPos5.y].collectible.setPosition(gridMatrix[argPos5.x][argPos5.y].rect.getPosition().x + 18, gridMatrix[argPos5.x][argPos5.y].rect.getPosition().y + 18);
}


///CollectiblesRemover
void Level::collectiblesRemover(const sf::Vector2u argStartIndex)
{
    //remove 3 collectibles in enemy base
    for(unsigned short i=0; i < 3; ++i)
    {
        gridMatrix[argStartIndex.x][argStartIndex.y+i].isCollected = true;
    }

    //remove 1 collectible at enemy base entrance
    gridMatrix[argStartIndex.x - 1][argStartIndex.y+1].isCollected = true;
}


///DecrementCollectiblesTotal
void Level::decrementCollectiblesTotal()
{
    --collectiblesTotal;
}


///CheckIfLevelCompleted
const bool Level::checkIfLevelCompleted()
{
    //if all collectibles eaten, level completed
    if(collectiblesTotal == 0)
        return true;
    else
        return false;
}


///Update
void Level::update(sf::Time& argDeltaTime)
{
    //enemies
    for(Enemy& i: enemies)
    {
        i.update(argDeltaTime);
    }
}


///Render
void Level::render(sf::RenderWindow& argWindow)
{
    //level layout
    argWindow.draw(levelMap);

    //rect components
    for(unsigned short i=0; i < 20; ++i)
    {
        for(unsigned short j=0; j < 19; ++j)
        {
            argWindow.draw(gridMatrix[i][j].rect);

            //if collectible not collected, render
            if(!gridMatrix[i][j].isCollected)
            {
                argWindow.draw(gridMatrix[i][j].collectible);
            }
            else
                ;
        }
    }

    //enemies
    for(Enemy& i: enemies)
    {
        argWindow.draw(i.getEnemySprt());
    }
}









