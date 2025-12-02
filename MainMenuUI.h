#include <SFML/Graphics.hpp>
#include "GameState.h"
#include <windows.h>   // used for clickable links in credits(windows)
#include <cstdlib>     // used for clickable links in credits(apple and linux)
#include "iostream"

#ifndef MAINMENUUI_H
#define MAINMENUUI_H


class MainMenuUI
{
//Data members:
private:
    sf::Font     font;              //Option font.
    std::vector<sf::Texture*> textures;       //Textures: title and logo.

    sf::Sprite   sprite;            //Sprite for title and logo.

    sf::Text     options[3];        //Array of options(3 options: Play, Credits, Quit).
    sf::Text     credits[4];        //Credits option info: Creator name, clickable links(github, youtube), and 'back' option.

    GameState&   refGameState;      //Reference to gameState.

    bool         isCredits;         //Is credits option pressed.
    bool         isMouseLPressed;   //Left mouse button pressed.


//Function members:
public:
    void run(sf::RenderWindow& argWindow,                 //Main menu loop.
             sf::Event& argEvent);

    void optionSelection(sf::RenderWindow& argWindow,     //Option selection.
                         sf::Vector2f argMousePos);

    void creditsLinkSelection(sf::Vector2f argMousePos);  //Credits option: info about the creator and 2 clickable links to gitHub and Youtube.

    void colorChangeOption(sf::Vector2f argMousePos);     //When mouse over text, text change color.
    void colorChangeCredits(sf::Vector2f argMousePos);    //When mouse over text, text change color.

    void render(sf::RenderWindow& argWindow);             //Render.


//Constructor-Destructor:
public:
    MainMenuUI(GameState& argGameState);

    virtual ~MainMenuUI();
};

#endif // MAINMENUUI_H
