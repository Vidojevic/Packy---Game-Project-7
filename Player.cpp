#include "Player.h"

Player::Player(std::vector<sf::Texture*>& argPlayerTexture)
               : refPlayerTexture(argPlayerTexture)
{
    ptrLevel      = nullptr;
    currDirection = "iddle";
    nextDirection = "iddle";
    speed         = /*150*/2;
    score         = 0;
    lives         = 3;
    currSprite    = 0;
    frameCnt      = 0;
    isAlive       = true;

    //playerSprite init
    playerSprt.setTexture(*refPlayerTexture[0]);
    playerSprt.setTextureRect(sf::IntRect(0, 0,  44, 44));
    playerSprt.setOrigin(playerSprt.getLocalBounds().width / 2, playerSprt.getLocalBounds().height / 2);
    playerSprt.setPosition(position);
}

Player::~Player()
{
    //ptrLevel
    if(ptrLevel != nullptr)
    {
        //no need for 'delete ptrLevel' because the object that this pointer points to is owned by another pointer!!!
        ptrLevel = nullptr;
    }
    else
        ;
}


///--------------------------------------------------------------------------  F U N C T I O N S  --------------------------------------------------------------------------------------------------

//GetPlayerSprt
sf::Sprite& Player::getPlayerSprt()
{
    return this->playerSprt;
}

//GetCurrDirection
std::string Player::getCurrDirection()const
{
    return this->currDirection;
}
//setCurrDirection
void Player::setCurrDirection(const std::string argDirection)
{
    this->currDirection = argDirection;
}

//SetNextDirection
void Player::setNextDirection(const std::string argDirection)
{
    this->nextDirection = argDirection;
}

//GetPosition
sf::Vector2f Player::getPosition()const
{
    return this->position;
}
//SetPosition
void Player::setPosition(const sf::Vector2f argPosition)
{
    startPosition = argPosition;
    position      = argPosition;
}

//GetScore, SetScore
unsigned short Player::getScore()const
{
    return this->score;
}
void Player::setScore(const unsigned short argPoints)
{
    this->score += argPoints;
}

//GetLives, SetLives, DecreaseLives
unsigned short Player::getLives()const
{
    return this->lives;
}
void Player::setLives(const unsigned short argLives)
{
    this->lives = argLives;
}
void Player::decreaseLives()
{
    this->lives -= 1;
}

//GetFrameCounter
unsigned short Player::getFrameCounter()const
{
    return this->frameCnt;
}

//GetIsAlive, SetIsAlive
bool Player::getIsAlive()const
{
    return this->isAlive;
}
void Player::setIsAlive(const bool argState)
{
    this->isAlive = argState;
}


///Move
void Player::move(sf::Time& argDeltaTime)
{
    //iddle
    if(currDirection == "iddle")
    {
        return;
    }
    //left
    else if(currDirection == "left")
    {
        position.x -= speed /** argDeltaTime.asSeconds()*/;
    }
    //right
    else if(currDirection == "right")
    {
        position.x += speed /** argDeltaTime.asSeconds()*/;
    }
    //up
    else if(currDirection == "up")
    {
        position.y -= speed /** argDeltaTime.asSeconds()*/;
    }
    //down
    else if(currDirection == "down")
    {
        position.y += speed /** argDeltaTime.asSeconds()*/;
    }
    else
        ;
}


///Animation
void Player::animation()
{
    //reset currSprite to 0 if value more then 2
    if(currSprite > 2)
    {
        currSprite = 0;
    }
    else
        ;

    //iddle
    if(currDirection == "iddle")
    {
        return;
    }
    //left
    else if(currDirection == "left")
    {
        //rotate sprite sheet if not in left position
        if(playerSprt.getRotation() != 0)
        {
            playerSprt.setRotation(0);
        }
        else
            ;

        //set texture rect
        playerSprt.setTextureRect(sf::IntRect(currSprite * 44, 0,  44, 44));
        //increment currSprite
        ++currSprite;
    }
    //right
    else if(currDirection == "right")
    {
        //rotate sprite sheet if not in right position
        if(playerSprt.getRotation() != 180)
        {
            playerSprt.setRotation(180);
        }
        else
            ;

        //set texture rect
        playerSprt.setTextureRect(sf::IntRect(currSprite * 44, 0,  44, 44));
        //increment currSprite
        ++currSprite;
    }
    //up
    else if(currDirection == "up")
    {
        //rotate sprite sheet if not in up position
        if(playerSprt.getRotation() != 90)
        {
            playerSprt.setRotation(90);
        }
        else
            ;

        //set texture rect
        playerSprt.setTextureRect(sf::IntRect(currSprite * 44, 0,  44, 44));
        //increment currSprite
        ++currSprite;
    }
    //down
    else if(currDirection == "down")
    {
        //rotate sprite sheet if not in down position
        if(playerSprt.getRotation() != 270)
        {
            playerSprt.setRotation(270);
        }
        else
            ;

        //set texture rect
        playerSprt.setTextureRect(sf::IntRect(currSprite * 44, 0,  44, 44));
        //increment currSprite
        ++currSprite;
    }
    else
        ;
}


///UpdateCurrDirection
void Player::updateCurrDirection()
{
    //convert current player position to 2d matrix index
    sf::Vector2u _player = findOccupiedTileIndex(position);

    //update cuurDirection when player in middle of tile
    unsigned short _positionX = (unsigned short)position.x - 10;   //10 is offset for better calculation
    unsigned short _positionY = (unsigned short)position.y - 15;   //15 is offset for better calculation
    if(_positionX % 50 == 0 && _positionY % 50 == 0)
    {
      //left
        //if player current movement is left and hits left wall, stop moving
        if(/*(nextDirection == "left" && position.x < 530) || (*/ currDirection == "left" && !ptrLevel->getGridMatrixElement(_player.x, _player.y - 1).walkable)
        {
            currDirection = "iddle";
        }
        //if next direction left, and tile walkable: move left
        else if(nextDirection == "left" && ptrLevel->getGridMatrixElement(_player.x, _player.y - 1).walkable)
        {
            currDirection = nextDirection;
        }
      //right
        //if player current movement is right and hits right wall, stop moving
        else if(/*(nextDirection == "right" && _player.y == 18) || (*/ currDirection == "right" && !ptrLevel->getGridMatrixElement(_player.x, _player.y + 1).walkable)
        {
            currDirection = "iddle";
        }
        //if next direction right, and tile walkable: move right
        else if(nextDirection == "right" && ptrLevel->getGridMatrixElement(_player.x, _player.y + 1).walkable)
        {
            currDirection = nextDirection;
        }
      //up
        //if player current movement is up and hits up wall, stop moving
        else if(currDirection == "up" && !ptrLevel->getGridMatrixElement(_player.x - 1, _player.y).walkable)
        {
            currDirection = "iddle";
        }
        //if next direction up, and tile walkable: move up
        else if(nextDirection == "up" && ptrLevel->getGridMatrixElement(_player.x - 1, _player.y).walkable)
        {
            currDirection = nextDirection;
        }
      //down
        //if player current movement is down and hits down wall, stop moving
        else if(currDirection == "down" && !ptrLevel->getGridMatrixElement(_player.x + 1, _player.y).walkable)
        {
            currDirection = "iddle";
        }
        //if next direction down, and tile walkable: move down
        else if(nextDirection == "down" && ptrLevel->getGridMatrixElement(_player.x + 1, _player.y).walkable)
        {
            currDirection = nextDirection;
        }
        else
            ;
    }
    else
        ;
}


///TeleportTiles
void Player::teleportTiles()
{
    //if player on the 0 tile(left map side) and player current movement 'left': teleport player to right map side
    if(position.x == 510)
    {
        position.x += 900;
        currDirection = "left";
        nextDirection = "left";
    }
    //if player on the 18 tile(right map side) and player current movement 'right': teleport player to left map side
    else if(position.x == 1410)
    {
        position.x -= 900;
        currDirection = "right";
        nextDirection = "right";
    }
    else
        ;
}


///FindOccupiedTile
const sf::Vector2u Player::findOccupiedTileIndex(sf::Vector2f argEntityPosition)
{
    sf::Vector2u   _tileIndex;
    unsigned short _tileSize = 50;

    _tileIndex.y = (unsigned short)(argEntityPosition.x-485) / _tileSize;
    _tileIndex.x = (unsigned short)(argEntityPosition.y-40)  / _tileSize;

    return _tileIndex;
}


///Restart
void Player::restart()
{
    currDirection = "iddle";
    nextDirection = "iddle";
    speed         = 2;
    currSprite    = 0;
    frameCnt      = 0;
    isAlive       = true;

    playerSprt.setTextureRect(sf::IntRect(0, 0,  44, 44));
    position = startPosition;
    playerSprt.setPosition(position);
}


///Update
void Player::update(sf::Time& argDeltaTime)
{
    //check if player on teleport tiles
    teleportTiles();

    //update current direction
    updateCurrDirection();

    //move player
    move(argDeltaTime);

    //update player position
    playerSprt.setPosition(position);

    //increment frameCounter
    frameCounter();

    //update player sprite(slow down animation)
    if(frameCnt % 3 == 1)
    {
        animation();
    }
    else
        ;
}


///FrameCounter
void Player::frameCounter()
{
    //if frameCnt value more then 60, reset
    if(frameCnt >= 60)
        frameCnt = 0;
    else
        ++frameCnt;
}












