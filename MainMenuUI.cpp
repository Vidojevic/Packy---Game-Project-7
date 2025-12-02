#include "MainMenuUI.h"

MainMenuUI::MainMenuUI(GameState& argGameState)
                       : refGameState(argGameState)
{
    isCredits       = false;
    isMouseLPressed = false;

    //textures initialization
    //title
    textures.emplace_back(new sf::Texture);
    textures.back()->loadFromFile("assets/UI/MainMenuUI/title.png");
    //logo
    textures.emplace_back(new sf::Texture);
    textures.back()->loadFromFile("assets/UI/MainMenuUI/logo.png");

    //sprite init with title
    sprite.setTexture(*textures[0]);
    sprite.setOrigin(sprite.getLocalBounds().width / 2, sprite.getLocalBounds().height / 2);
    sprite.setPosition(1050,470);

    //font init
    font.loadFromFile("assets/UI/MainMenuUI/font0.ttf");
    //options
    unsigned short _offset = 0;
    for(unsigned short i=0; i < 3; ++i)
    {
        options[i].setFont(font);
        options[i].setPosition(200,400 + _offset);
        options[i].setCharacterSize(30);
        options[i].setFillColor(sf::Color::White);
        _offset += 50;
    }
    options[0].setString("PLAY");
    options[1].setString("CREDITS");
    options[2].setString("QUIT");

    //credits
    _offset = 0;
    for(unsigned short i=0; i < 4; ++i)
    {
        credits[i].setFont(font);
        credits[i].setPosition(800,400 + _offset);
        credits[i].setFillColor(sf::Color::White);
        _offset += 50;
    }
    credits[0].setString("Sasa Vidojevic");
    credits[0].setCharacterSize(30);
    credits[1].setString("gitHub.com");
    credits[1].setCharacterSize(22);
    credits[2].setString("Youtube.com");
    credits[2].setCharacterSize(22);
    credits[2].setPosition(800,480);
    credits[3].setString("back");
    credits[3].setCharacterSize(22);
    credits[3].setPosition(800,580);

}

MainMenuUI::~MainMenuUI()
{
}


///--------------------------------------------------------------------------  F U N C T I O N S  --------------------------------------------------------------------------------------------------


///Run
void MainMenuUI::run(sf::RenderWindow& argWindow, sf::Event& argEvent)
{
    while(refGameState.mainMenu())
    {
        //event loop
        while(argWindow.pollEvent(argEvent))
        {
            //left mouse button pressed
            if(sf::Mouse::isButtonPressed(sf::Mouse::Left) && !isMouseLPressed)
            {
                isMouseLPressed = true;
            }
            else
                ;
        }

        //mouse position
        sf::Vector2i mousePos(sf::Mouse::getPosition(argWindow));         //Taking mouse position relative to view window.
        sf::Vector2f worldPos = argWindow.mapPixelToCoords(mousePos);     //Converting mouse position to coordinates relative to world.


        if(!isCredits && (mousePos.x > 150 && mousePos.x < 400) && (mousePos.y > 350 && mousePos.y < 550))
        {
            //option chnage color
            colorChangeOption(worldPos);
            //option selection and execution
            optionSelection(argWindow, worldPos);
        }
        else if(isCredits && (mousePos.x > 700 && mousePos.x < 1000) && (mousePos.y > 350 && mousePos.y < 700))
        {
            //option chnage color
            colorChangeCredits(worldPos);
            //option selection and execution
            creditsLinkSelection(worldPos);
        }
        else
            ;


        ///render
        render(argWindow);
    }
}


///OptionSelection
void MainMenuUI::optionSelection(sf::RenderWindow& argWindow, sf::Vector2f argMousePos)
{
    //start game
    if(options[0].getGlobalBounds().contains(argMousePos) && isMouseLPressed)
    {
        isMouseLPressed = false;

        refGameState.setMainMenu(false);
        refGameState.setGame(true);
    }
    //credits
    else if(options[1].getGlobalBounds().contains(argMousePos) && isMouseLPressed)
    {
        isMouseLPressed = false;
        isCredits       = true;

        //change sprite to logo
        sprite.setTexture(*textures[1], true);   // 'true' allows sprite to resize to texture size.
        sprite.setPosition(1010,640);

        //reset option 'Credits' color to white
        options[1].setFillColor(sf::Color::White);
    }
    //quit game
    else if(options[2].getGlobalBounds().contains(argMousePos) && isMouseLPressed)
    {
        isMouseLPressed = false;

        refGameState.setMainMenu(false);
        argWindow.close();
    }
    else
        isMouseLPressed = false;;
}


///CreditsLinkSelection
void MainMenuUI::creditsLinkSelection(sf::Vector2f argMousePos)
{
    //gitHub link
    if(credits[1].getGlobalBounds().contains(argMousePos) && isMouseLPressed)
    {
        isMouseLPressed = false;

        //reset github link color to white
        credits[1].setFillColor(sf::Color::White);

        //ShellExecuteA(NULL, "open", "https://github.com/Vidojevic", NULL, NULL, SW_SHOWNORMAL);
        std::string url = "https://github.com/Vidojevic";
        #ifdef _WIN32
        ShellExecuteA(NULL, "open", url.c_str(), NULL, NULL, SW_SHOWNORMAL);    //windows
        #elif __linux__
        system(("xdg-open " + url).c_str());                                    //linux
        #elif __APPLE__
        system(("open " + url).c_str());                                        //apple
        #endif
    }
    //youtube link
    else if(credits[2].getGlobalBounds().contains(argMousePos) && isMouseLPressed)
    {
        isMouseLPressed = false;

        //reset youtube link color to white
        credits[2].setFillColor(sf::Color::White);

        //ShellExecuteA(NULL, "open", "www.youtube.com/channel/UCSmffYzrZ9mYc79OAnAOTVA", NULL, NULL, SW_SHOWNORMAL);
        std::string url = "www.youtube.com/channel/UCSmffYzrZ9mYc79OAnAOTVA";
        #ifdef _WIN32
        ShellExecuteA(NULL, "open", url.c_str(), NULL, NULL, SW_SHOWNORMAL);     //windows
        #elif __linux__
        system(("xdg-open " + url).c_str());                                     //linux
        #elif __APPLE__
        system(("open " + url).c_str());                                         //apple
        #endif
    }
    //'back' option
    else if(credits[3].getGlobalBounds().contains(argMousePos) && isMouseLPressed)
    {
        isMouseLPressed = false;
        isCredits       = false;

        //change sprite to title
        sprite.setTexture(*textures[0], true);   // 'true' allows sprite to resize to texture size.
        sprite.setPosition(1050,470);

        //reset option 'Back' color to white
        credits[3].setFillColor(sf::Color::White);
    }
    else
        isMouseLPressed = false;
}


///ColorChangeOption
void MainMenuUI::colorChangeOption(sf::Vector2f argMousePos)
{
    for(unsigned short i=0; i < 3; ++i)
    {
        //if mouse over option, change text color
        if(options[i].getGlobalBounds().contains(argMousePos))
        {
            options[i].setFillColor(sf::Color::Green);
        }
        else
        {
            options[i].setFillColor(sf::Color::White);
        }
    }
}


///ColorChangeCredits
void MainMenuUI::colorChangeCredits(sf::Vector2f argMousePos)
{
    for(unsigned short i=1; i < 4; ++i)
    {
        //if mouse over option, change text color
        if(credits[i].getGlobalBounds().contains(argMousePos))
        {
            credits[i].setFillColor(sf::Color(135,206,250));
        }
        else
        {
            credits[i].setFillColor(sf::Color::White);
        }
    }
}


///Render
void MainMenuUI::render(sf::RenderWindow& argWindow)
{
    argWindow.clear(sf::Color::Black);

    //main menu
    if(!isCredits)
    {
        for(unsigned short i=0; i < 3; ++i)
        {
            argWindow.draw(options[i]);
            argWindow.draw(sprite);
        }
    }
    else
        ;
    //credits
    if(isCredits)
    {
        for(unsigned short i=0; i < 4; ++i)
        {
            argWindow.draw(credits[i]);
            argWindow.draw(sprite);
        }
    }
    else
        ;

    argWindow.display();
}


























