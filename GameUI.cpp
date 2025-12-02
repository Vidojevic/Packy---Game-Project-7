#include "GameUI.h"

GameUI::GameUI(const sf::Vector2f argMapPosition)
{
    //livesTexture initialization
    livesTexture.loadFromFile("assets/UI/GameUI/lifeTexture.png");
    //life sprites init
    unsigned short _offset = 0;
    for(unsigned short i=0; i < 3; ++i)
    {
        lives[i].isActive = true;
        lives[i].sprite.setTexture(livesTexture);
        lives[i].sprite.setOrigin(lives[i].sprite.getLocalBounds().width / 2, lives[i].sprite.getLocalBounds().height / 2);
        lives[i].sprite.setPosition(argMapPosition.x + (1020 + _offset), argMapPosition.y + 70);
        _offset += 50;
    }

    //font init
    font.loadFromFile("assets/UI/GameUI/font0.ttf");
    //level text init
    level.setFont(font);
    level.setString("Level 1");
    level.setPosition(argMapPosition.x + 1000, argMapPosition.y);
    level.setCharacterSize(30);
    level.setFillColor(sf::Color::White);
    //score text init
    score.setFont(font);
    score.setString("Score 0");
    score.setPosition(argMapPosition.x + 1000, argMapPosition.y + 400);
    score.setCharacterSize(35);
    score.setFillColor(sf::Color::White);
    //message text init
    message.text.setFont(font);
    message.text.setString("");
    message.text.setPosition(argMapPosition.x + 257, argMapPosition.y + 350);
    message.text.setCharacterSize(45);
    message.text.setOutlineColor(sf::Color::Black);
    message.text.setOutlineThickness(2);
    message.text.setFillColor(sf::Color::White);
}

GameUI::~GameUI()
{
}


///--------------------------------------------------------------------------  F U N C T I O N S  --------------------------------------------------------------------------------------------------

///UpdateLives
void GameUI::updateLives(const unsigned short argLivesTotal)
{
    //set sprite(s) to not active
    for(unsigned short i=argLivesTotal; i < 3; ++i)
    {
        lives[argLivesTotal].isActive = false;
    }
}


///UpdateLevel
void GameUI::updateLevel(const unsigned short argLevel)
{
    level.setString("Level " + std::to_string(argLevel));
}


///UpdateScore
void GameUI::updateScore(const unsigned short argScoreTotal)
{
    score.setString("Score " + std::to_string(argScoreTotal));
}


///UpdateMessageGetReady
void GameUI::updateMessageGetReady(const unsigned short argCountdown)
{
    //make active message text if not yet active
    if(!message.isActive)
    {
        message.isActive = true;
        message.text.setPosition(825,387);
    }
    else
        ;

    //set message to not-active if argCountdown value 0, else update message and display
    if(argCountdown == 0)
        message.isActive = false;
    else
        //update message
        message.text.setString("GET READY\n      " + std::to_string(argCountdown));
}


///UpdateMessageLevelCompleted
void GameUI::updateMessageLevelCompleted(const unsigned short argCountdown)
{
    //make active message text if not yet active
    if(!message.isActive)
    {
        message.isActive = true;
        message.text.setPosition(745,387);
    }
    else
        ;

    //set message to not-active if argCountdown value 0, else update message and display
    if(argCountdown == 0)
        message.isActive = false;
    else
        //update message
        message.text.setString("LEVEL COMPLETED\n          " + std::to_string(argCountdown));
}


///UpdateMessageGameFinished
void GameUI::updateMessageGameFinished(const unsigned short argCountdown)
{
    //if message not active, set message to active and set string
    if(!message.isActive)
    {
        message.isActive = true;
        message.text.setPosition(699,387);
        message.text.setString("THANKS FOR PLAYING");
    }
    else
    {
        //when countdown 0, set message to not active
        if(argCountdown == 0)
            message.isActive = false;
        else
            ;
    }
}


///UpdateMessageGameOver
void GameUI::updateMessageGameOver(const unsigned short argCountdown)
{
    //if message not active, set message to active and set string
    if(!message.isActive)
    {
        message.isActive = true;
        message.text.setPosition(825,387);
        message.text.setString("GAME OVER");
    }
    else
    {
        //when countdown 0, set message to not active
        if(argCountdown == 0)
            message.isActive = false;
        else
            ;
    }
}


///Render
void GameUI::render(sf::RenderWindow& argWindow)
{
    //life sprites
    for(unsigned short i=0; i < 3; ++i)
    {
        //if active, render
        if(lives[i].isActive)
            argWindow.draw(lives[i].sprite);
        else
            ;
    }

    //level text
    argWindow.draw(level);

    //score text
    argWindow.draw(score);

    //message
    if(message.isActive)
        argWindow.draw(message.text);
    else
        ;
}


























