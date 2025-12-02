#include "Enemy.h"

Enemy::Enemy(std::vector<sf::Texture*>& argEnemyTextures, sf::Vector2f argPosition)
             : refEnemyTextures(argEnemyTextures)
{
    enemyAI          = nullptr;
    direction        = "iddle";
    position.x       = argPosition.x;
    position.y       = argPosition.y;
    startPosition.x  = argPosition.x;
    startPosition.y  = argPosition.y;
    currentState     = "normal";
    speed            = /*150*/2;
    currSprite       = 0;
    frameCnt         = 0;
    stateDurationCnt = 0;
    isAlive          = true;
    isVulnerable     = false;

    //enemySprite init
    enemySprt.setTexture(*refEnemyTextures[0]);
    enemySprt.setTextureRect(sf::IntRect(0, 0,  44, 44));
    enemySprt.setOrigin(enemySprt.getLocalBounds().width / 2, enemySprt.getLocalBounds().height / 2);
    enemySprt.setPosition(position);
}

Enemy::~Enemy()
{
    delete enemyAI;
    enemyAI = nullptr;
}


///--------------------------------------------------------------------------  F U N C T I O N S  --------------------------------------------------------------------------------------------------

//GetEnemySprt
sf::Sprite& Enemy::getEnemySprt()
{
    return this->enemySprt;
}

//GetEnemyAI
IEnemyAI*& Enemy::getEnemyAI()
{
    return this->enemyAI;
}

//GetPosition, SetPosition
sf::Vector2f Enemy::getPosition()const
{
    return this->position;
}
void Enemy::setPosition(const sf::Vector2f argPosition)
{
    this->position = argPosition;
}

//SetDirection
void Enemy::setDirection(const std::string argDirection)
{
    this->direction = argDirection;
}

//GetCurrentState, SetCurrentState
std::string Enemy::getCurrentState()const
{
    return this->currentState;
}
void Enemy::setCurrentState(const bool argState)
{
    this->currentState = argState;
}

//SetFrameCnt
void Enemy::setFrameCnt(const unsigned short argValue)
{
    this->frameCnt = argValue;
}

//GetIsAlive, SetIsAlive
const bool Enemy::getIsAlive()const
{
    return this->isAlive;
}
void Enemy::setIsAlive(const bool argState)
{
    this->isAlive = argState;
}

//GetIsVulnerable, SetIsVulnerable
const bool Enemy::getIsVulnerable()const
{
    return this->isVulnerable;
}
void Enemy::setIsVulnerable(const bool argState)
{
    this->isVulnerable = argState;
}

//ClearNextMoveDirections
void Enemy::clearNextMoveDirections()
{
    enemyAI->getNextMoveDirections().clear();
}


///Move
void Enemy::move(sf::Time& argDeltaTime)
{
    //left
    if(direction == "left")
    {
        position.x -= speed /** argDeltaTime.asSeconds()*/;
    }
    //right
    else if(direction == "right")
    {
        position.x += speed /** argDeltaTime.asSeconds()*/;
    }
    //up
    else if(direction == "up")
    {
        position.y -= speed /** argDeltaTime.asSeconds()*/;
    }
    //down
    else if(direction == "down")
    {
        position.y += speed /** argDeltaTime.asSeconds()*/;
    }
    else
        ;
}


///MoveAnimation
void Enemy::moveAnimation()
{
    //reset currSprite to 0 if value more then 1
    if(currSprite > 1)
    {
        currSprite = 0;
    }
    else
        ;

    //left
    if(direction == "left")
    {
        //set texture rect
        enemySprt.setTextureRect(sf::IntRect((currSprite+0) * 44, 0,  44, 44));
        //increment currSprite
        ++currSprite;
    }
    //right
    else if(direction == "right")
    {
        //set texture rect
        enemySprt.setTextureRect(sf::IntRect((currSprite+2) * 44, 0,  44, 44));
        //increment currSprite
        ++currSprite;
    }
    //up
    else if(direction == "up")
    {
        //set texture rect
        enemySprt.setTextureRect(sf::IntRect((currSprite+6) * 44, 0,  44, 44));
        //increment currSprite
        ++currSprite;
    }
    //down
    else if(direction == "down")
    {
        //set texture rect
        enemySprt.setTextureRect(sf::IntRect((currSprite+4) * 44, 0,  44, 44));
        //increment currSprite
        ++currSprite;
    }
    else
        ;
}


///VulnerableAnimation
void Enemy::vulnerableAnimation()
{
    //reset currSprite to 0 if value more then 1
    if(currSprite > 1)
    {
        currSprite = 0;
    }
    else
        ;

    //set texture rect
    enemySprt.setTextureRect(sf::IntRect((currSprite+8) * 44, 0,  44, 44));
    //increment currSprite
    ++currSprite;
}


///TransitionAnimation
void Enemy::transitionAnimation()
{
    //reset currSprite to 0 if value more then 1
    if(currSprite > 1)
    {
        currSprite = 0;
    }
    else
        ;

    //set texture rect
    enemySprt.setTextureRect(sf::IntRect((currSprite+9) * 44, 0,  44, 44));
    //increment currSprite
    ++currSprite;
}


///DeathAnimation
void Enemy::deathAnimation()
{
    //reset currSprite to 0
    currSprite = 0;

    //left
    if(direction == "left")
    {
        //set texture rect
        enemySprt.setTextureRect(sf::IntRect((currSprite+12) * 44, 0,  44, 44));
    }
    //right
    else if(direction == "right")
    {
        //set texture rect
        enemySprt.setTextureRect(sf::IntRect((currSprite+13) * 44, 0,  44, 44));
    }
    //up
    else if(direction == "up")
    {
        //set texture rect
        enemySprt.setTextureRect(sf::IntRect((currSprite+14) * 44, 0,  44, 44));
    }
    //down
    else if(direction == "down")
    {
        //set texture rect
        enemySprt.setTextureRect(sf::IntRect((currSprite+15) * 44, 0,  44, 44));
    }
    else
        ;
}


///Restart
void Enemy::restart()
{
    clearNextMoveDirections();
    direction        = "iddle";
    position         = startPosition;
    currentState     = "normal";
    speed            = /*150*/2;
    currSprite       = 0;
    frameCnt         = 0;
    stateDurationCnt = 0;
    isAlive          = true;
    isVulnerable     = false;
}


///ChangeState
void Enemy::changeState(const std::string argState)
{
    if(argState == "normal")
    {
        currentState = argState;
        isAlive      = true;
        isVulnerable = false;
        //reset frame counter
        frameCnt = 0;

        //if speed not 2(transition from dead to alive), set speed to normal(2)
        if(speed != 2)
        {
            //change speed
            speed = 2;
        }
        else
            ;

        //clear all next directions, new attack directions will be applied
        clearNextMoveDirections();
    }
    else if(argState == "frighten")
    {
        currentState = argState;
        isAlive      = true;
        isVulnerable = true;
        //reset state duration counter
        stateDurationCnt = 0;
        //reset frame counter
        frameCnt = 0;

        //clear all next directions, new flee directions will be applied
        clearNextMoveDirections();
    }
    else if(argState == "dead")
    {
        currentState = argState;
        isAlive      = false;
        isVulnerable = false;
        //reset frame counter
        frameCnt = 0;

        //increase speed(returning to base)
        speed = 5;
        //adjust enemy position to speed change
        adjustPosToSpeed(speed);

        //clear all next directions, new enemy base directions will be applied
        clearNextMoveDirections();
    }
    else
        ;
}


///AdjustPosToSpeed
void Enemy::adjustPosToSpeed(unsigned short argSpeed)
{
    int _tempPosXInt = static_cast<int>(position.x);
    int _tempPosYInt = static_cast<int>(position.y);

    if(direction == "left")
    {
        while(_tempPosXInt % argSpeed != 0)
        {
            --position.x;
            --_tempPosXInt;
        }
    }
    else if(direction == "right")
    {
        while(_tempPosXInt % argSpeed != 0)
        {
            ++position.x;
            ++_tempPosXInt;
        }
    }
    else if(direction == "up")
    {
        while(_tempPosYInt % argSpeed != 0)
        {
            --position.y;
            --_tempPosYInt;
        }
    }
    else if(direction == "down")
    {
        while(_tempPosYInt % argSpeed != 0)
        {
            ++position.y;
            ++_tempPosYInt;
        }
    }
    else
        ;
}


///Update
void Enemy::update(sf::Time& argDeltaTime)
{
    //move enemy
    move(argDeltaTime);

    //update enemy position
    enemySprt.setPosition(position);

    //increment frameCounter
    frameCounter();

    //update enemy sprite(slow down animation)
    if(frameCnt % 15 == 1)
    {
        //move animation
        if(isAlive && !isVulnerable)
        {
            moveAnimation();
        }
        //death animation(eyes)
        else if(!isAlive && !isVulnerable)
        {
            deathAnimation();
        }
        //vulnerable animation
        else if(isAlive && isVulnerable)
        {
            if(stateDurationCnt < 20)
                vulnerableAnimation();

            else if(stateDurationCnt < 30)
                transitionAnimation();

            else if(stateDurationCnt == 30)
                changeState("normal");

            ++stateDurationCnt;
        }
        else
            ;
    }
    else
        ;
}


///FrameCounter
void Enemy::frameCounter()
{
    //if frameCnt value more then 60, reset
    if(frameCnt >= 60)
        frameCnt = 0;
    else
        ++frameCnt;
}












