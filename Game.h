#include <SFML/Graphics.hpp>
#include "Assets.h"
#include "Player.h"
#include "Enemy.h"
#include "Level.h"
#include "LevelManager.h"
#include "MapGridEditor.h"
#include "Collisions.h"
#include "GameUI.h"
#include "GameState.h"
#include <cstdlib> // For srand() and rand()
#include <ctime>   // For time()
#include <iostream>

#ifndef GAME_H
#define GAME_H


class Game
{
//Data members:
private:
    GameUI         gameUI;                //Game user interface(lives, score, level).
    Player         player;                //Player composition.
    LevelManager   levelManager;          //Level manager.
    GameState&     refGameState;          //Reference to Game state.
    Collisions     collisions;            //Collisions detection and resolution.
    MapGridEditor  mapGridEditor;         //Used to edit level map grids to set tiles to walkable or non-walkable. Used only in development stage.

    unsigned short countdown;             //UI message duration(5 seconds). Used in messageUI function.
    unsigned short frameCounter;          //Used to count frames. Used in messageUI function.

    unsigned short maxLevel;              //Number of levels in the game.

    bool           isMouseLPressed;       //Is left mouse button pressed.
    bool           isMouseRPressed;       //Is right mouse button pressed.



//Function members:
public:
    void run(sf::RenderWindow& argWindow,                     //Run. Main game loop.****
             sf::Event&        argEvent);

    inline void createFirstLevel();                           //Used at start of the game to create level 1.

    inline void enemyAI();                                    //Executes enemies AI.

    inline void keyboardInput(sf::Event& argEvent);           //Handles player keyboard input.

    inline void gameCollisions(Collisions& argCollisions);    //Collisions: player-enemy and player-collectibles.

    inline void update(sf::Time argElapsedTime);              //Update.

    inline void render(sf::RenderWindow& argWindow);          //Render.

//message UI
    inline void messageUI();                                  //Shows message on screen for some amount of time. Messages: 'Level Completed', 'Thanks for Playing', 'Game Over'...

    inline void messageGetReady();                            //At start of the game, show message "Get Ready". Used only once at level 1. Used in messageUI function.
    inline void messageLevelComplete();                       //Level Complete message. Used in messageUI function.
    inline void messageGameComplete();                        //Thanks for Playing message. Used in messageUI function.
    inline void messageGameOver();                            //Game Over message. Used in messageUI function.



//Constructor-Destructor:
public:
    Game(Assets& argAssets, GameState& argGameState);

    virtual ~Game();
};

#endif // GAME_H
