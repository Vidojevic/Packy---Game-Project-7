#include <SFML/Graphics.hpp>
#include "Enemy.h"
#include "RectComponents.h"
#include <fstream>
#include "Assets.h"
#include <iostream>

#ifndef LEVEL_H
#define LEVEL_H


class Level
{
//Data members:
private:
    std::vector<std::vector<RectComponents>> gridMatrix;    //Stores grid RectComponents in a 2d vector. All level maps are the same size x=19, y=20 rects(1 rect=50x50pxl).

    std::vector<Enemy>          enemies;                    //Level enemies. Created in AsbtractFactoryLevel classes.

    sf::Sprite                  levelMap;                   //Level map sprite.

    unsigned short              collectiblesTotal;          //Total collectibles on the map(level). When all collectibles eaten by player, level completed.
                                                            //Initialized in function setNormalCollectibles.


//Function members:
public:
    std::vector<std::vector<RectComponents>>& getGridMatrix();                //Getter for gridMatrix vector of vectors.
    RectComponents& getGridMatrixElement(const unsigned short argIndexX,      //Getter for single element in gridMatrix.
                                         const unsigned short argIndexY);

    std::vector<Enemy>& getEnemies();                                         //Geter for enemies vector.
    Enemy&              getEnemy(const unsigned short argIndex);              //Getter for single enemy.

    const unsigned short getCollectiblesTotal()const;                         //Getter for collectiblesTotal.

public:
//setting up level
    void createLevelMap(sf::Texture* argTexture,                              //Initializes levelMap sprite.
                        sf::Vector2f argPosition);

    void createLevelMapGrid();                                                //Initializes gridMatrix, creates map grid.

    void loadWalkableTiles(std::string argFilePath);                          //Initializes grid elements walkable values in gridMatrix, loading those values from file.

    void setCollectibles(Assets& argAssets,                                   //Sets on all tile collectibles of normal type, and then sets 4 frighten type collectibles.
                         const sf::Vector2u argFrightenCollPos1,
                         const sf::Vector2u argFrightenCollPos2,
                         const sf::Vector2u argFrightenCollPos3,
                         const sf::Vector2u argFrightenCollPos4,
                         const sf::Vector2u argFrightenCollPos5,
                         const sf::Vector2u argCollectibleRemoverStartIndex);    //Removes collectibles on 3 tiles from starting index. Used to remove collectibles from enemy base.
private:
    void setNormalCollectibles(Assets& argAssets);                            //Sets on all tiles collectibles of normal type(10 points when collected). Used in function setCollectibles.
    void setFrightenCollectibles(Assets& argAssets,                           //Sets on 5 tiles frighten type collectible. Used in function setCollectibles.
                                 const sf::Vector2u argPos1,
                                 const sf::Vector2u argPos2,
                                 const sf::Vector2u argPos3,
                                 const sf::Vector2u argPos4,
                                 const sf::Vector2u argPos5);
    void collectiblesRemover(const sf::Vector2u argStartIndex);               //Removes collectibles from 3 neighboring tiles(in enemy base). Arg is starting tile index.
public:
    void decrementCollectiblesTotal();                                        //When collectible eaten by player, reduce collectibleTotal by 1. When 0, level completed
    const bool checkIfLevelCompleted();                                       //Every time a collectible is eaten, check if all collectibles eaten- if yes level complete.

public:
    void update(sf::Time& argDeltaTime);                                      //Update all level elements(enemies, colectables..)

    void render(sf::RenderWindow& argWindow);                                 //Rendering.



//Constructor-Destructor:
public:
    Level();
    virtual ~Level();
};

#endif // LEVEL_H
