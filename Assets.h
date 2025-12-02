#include <SFML/Graphics.hpp>

#ifndef ASSETS_H
#define ASSETS_H


class Assets
{
//Data members:
private:
    std::vector<sf::Texture*> playerTexture;          //Player movement texture.

    std::vector<sf::Texture*> enemyRedTexture;        //Enemy movement red texture.
    std::vector<sf::Texture*> enemyPinkTexture;       //Enemy movement pink texture.
    std::vector<sf::Texture*> enemyBrownTexture;      //Enemy movement brown texture.
    std::vector<sf::Texture*> enemyBlueTexture;       //Enemy movement blue texture.

    std::vector<sf::Texture*> levelTextures;          //Level layout textures.
    std::vector<sf::Texture*> collectibleTextures;    //Collectible textures(normal collectible and frighten collectible).


//Function members:
public:
    std::vector<sf::Texture*>& getPlayerTextures();
    std::vector<sf::Texture*>& getEnemyRedTextures();
    std::vector<sf::Texture*>& getEnemyPinkTextures();
    std::vector<sf::Texture*>& getEnemyBrownTextures();
    std::vector<sf::Texture*>& getEnemyBlueTextures();

    sf::Texture* getPlayerTexture(const unsigned short argIndex);           //Get single player texture.
    sf::Texture* getEnemyRedTexture(const unsigned short argIndex);         //Get single enemy red texture.
    sf::Texture* getEnemyPinkTexture(const unsigned short argIndex);        //Get single enemy pink texture.
    sf::Texture* getEnemyBrownTexture(const unsigned short argIndex);       //Get single enemy brown texture.
    sf::Texture* getEnemyBlueTexture(const unsigned short argIndex);        //Get single enemy blue texture.

    sf::Texture* getLevelTexture(const unsigned short argIndex);            //Get single level layout texture.
    sf::Texture* getNormalCollectibleTexture();                             //Get normal collectible texture.
    sf::Texture* getFrightenCollectibleTexture();                           //Get frighten collectible texture.


//Constructor-Destructor:
public:
    Assets();
    virtual ~Assets();
};

#endif // ASSETS_H
