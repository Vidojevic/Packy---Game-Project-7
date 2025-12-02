#include <SFML/Graphics.hpp>
#include "GameUIComponents.h"

#ifndef GAMEUI_H
#define GAMEUI_H


class GameUI
{
//Data members:
private:
    sf::Font         font;            //Text font.
    sf::Texture      livesTexture;    //Lives texture.

    GameUIComponents lives[3];        //Life sprites. Updated in Player->decreaseLives.
    sf::Text         level;           //Current level. Updated in Game->gameCollisons.
    sf::Text         score;           //Current score. Updated in Player->setScore.

    TextComponent    message;         //Message on screen: Level Completed + countdown, Game Completed, or Game Over.


//Function members:
public:
    void updateLives(const unsigned short argLivesTotal);                     //Update current lives on screen.

    void updateLevel(const unsigned short argLevel);                          //Update current level on screen.

    void updateScore(const unsigned short argScoreTotal);                     //Update current score on screen.

//messages
    void updateMessageGetReady(const unsigned short argCountdown);            //Update message Get Ready + countdown. Used only once at level 1.
    void updateMessageLevelCompleted(const unsigned short argCountdown);      //Update message Level Completed + countdown.
    void updateMessageGameFinished(const unsigned short argCountdown);        //Update message Game Finished.
    void updateMessageGameOver(const unsigned short argCountdown);            //Update message to Game Over.

//render
    void render(sf::RenderWindow& argWindow);                                 //Render.


//Constructor-Destructor:
public:
    GameUI(const sf::Vector2f argMapPosition);

    virtual ~GameUI();
};

#endif // GAMEUI_H
