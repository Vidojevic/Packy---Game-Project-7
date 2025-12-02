#include <SFML/Graphics.hpp>
#include "Assets.h"
#include "GameState.h"
#include "MainMenuUI.h"
#include "Game.h"



int main()
{
    Assets     assets;                        //Game assets.
    GameState  gameState;                     //Game states.
    sf::Event  event;

    const unsigned WINDOW_WIDTH  = 1920;
    const unsigned WINDOW_HEIGHT = 1080;

    sf::RenderWindow window(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Packy", sf::Style::Fullscreen);
    window.setFramerateLimit(60);

    while(window.isOpen())
    {
        //event loop
        while(window.pollEvent(event))
        {
            ;
        }

        //main menu
        if(gameState.mainMenu())
        {
            MainMenuUI mainMenuUI(gameState);
            //main menu loop
            mainMenuUI.run(window, event);
        }
        //game
        else if(gameState.game())
        {
            Game game(assets, gameState);
            //game loop
            game.run(window, event);
        }
        else
            ;
    }

    return 0;
}

