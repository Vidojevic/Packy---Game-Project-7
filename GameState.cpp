#include "GameState.h"

GameState::GameState()
{
    isMainMenu = true;
    isGame     = false;
    isPlay     = false;
    isPaused   = false;
}

GameState::~GameState()
{
}


///--------------------------------------------------------------------------  F U N C T I O N S  --------------------------------------------------------------------------------------------------

//MainMenu, SetMainMenu
const bool GameState::mainMenu()const
{
    return this->isMainMenu;
}
void GameState::setMainMenu(const bool argState)
{
    this->isMainMenu = argState;
}


//Game, SetGame
const bool GameState::game()const
{
    return this->isGame;
}
void GameState::setGame(const bool argState)
{
    this->isGame = argState;
}


//Play, SetPlay
const bool GameState::play()const
{
    return this->isPlay;
}
void GameState::setPlay(const bool argState)
{
    this->isPlay = argState;
}


//Paused, SetPaused
const bool GameState::paused()const
{
    return this->isPaused;
}
void GameState::setPaused(const bool argState)
{
    this->isPaused = argState;
}
