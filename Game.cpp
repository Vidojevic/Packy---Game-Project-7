#include "Game.h"

Game::Game(Assets& argAssets, GameState& argGameState)
           : gameUI(sf::Vector2f(485,40)),
             player(argAssets.getPlayerTextures()),
             levelManager(argAssets, player),
             refGameState(argGameState),
             collisions(player, gameUI)
{
    countdown       = 5;
    frameCounter    = 0;
    maxLevel        = 2;
    isMouseLPressed = false;
    isMouseRPressed = false;
}

Game::~Game()
{
}


///--------------------------------------------------------------------------  F U N C T I O N S  --------------------------------------------------------------------------------------------------

///Run
void Game::run(sf::RenderWindow& argWindow, sf::Event& argEvent)
{
    //srand
    srand (time(NULL));
    //delta time
    sf::Clock clock;
    sf::Time  elapsedTime;
    //create level 1
    createFirstLevel();

    while(refGameState.game())
    {
        //event loop
        while(argWindow.pollEvent(argEvent))
        {
            //Esc - exit game
            if(sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
            {
                refGameState.setGame(false);
                argWindow.close();
            }
            else
                ;
            //player keyboard input(keyborad and mouse input), if game play state
            if(refGameState.play())
            {
                keyboardInput(argEvent);
            }
            else
                ;
        }

        //GAME PAUSED - when level completed, start countdown before next level
        if(refGameState.paused())
        {
            messageUI();
        }
        //PLAY GAME
        else if(refGameState.play())
        {
            //enemy AI
            enemyAI();

            //collisions
            gameCollisions(collisions);
        }
        else
            ;


    //edits map grid tiles to walkable or not-walkable
       // mapGridEditor.mapGridEditor(isMouseLPressed, isMouseRPressed, levelManager.getCurrentLevel(), argWindow);



        ///Update
        elapsedTime = clock.restart();         //update delta time(elapsed time) before movement and animation(before update functions)

        //if game state play, update
        if(refGameState.play())
        {
            update(elapsedTime);
        }
        else
            ;

        ///Rendering
        render(argWindow);
    }
}


///CreateFirstLevel
void Game::createFirstLevel()
{
    //create level 1
    levelManager.nextLevel();

    //pause game
    refGameState.setPaused(true);
    refGameState.setPlay(false);
    //show message to "Get Ready"
    gameUI.updateMessageGetReady(countdown);
}


///EnemyAI
void Game::enemyAI()
{
    for(Enemy& i: levelManager.getCurrentLevel()->getEnemies())
    {
        //update enemyAI and direction when enemy in middle of tile
        unsigned short _positionX = (unsigned short)i.getPosition().x - 10;   //10 is offset for better calculation
        unsigned short _positionY = (unsigned short)i.getPosition().y - 15;   //15 is offset for better calculation
        if(_positionX % 50 == 0 && _positionY % 50 == 0)
        {
            //if Enemy->nextMoveDirections vector empty(no more move directions), execute AI to find and store new movement directions in this vector
            if(i.getEnemyAI()->getNextMoveDirections().empty())
            {
                i.getEnemyAI()->executeAI(i.getPosition(), player.getPosition());
            }
            else
                ;

            //update direction
            i.setDirection(i.getEnemyAI()->changeDirection());
        }
        else
            ;
    }
}


///KeyboardInput
void Game::keyboardInput(sf::Event& argEvent)
{
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
    {
        player.setNextDirection("left");
    }
    else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
    {
        player.setNextDirection("right");
    }
    else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
    {
        player.setNextDirection("up");
    }
    else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
    {
        player.setNextDirection("down");
    }
    //mouse L button pressed
    else if(sf::Mouse::isButtonPressed(sf::Mouse::Left) && !isMouseLPressed)
    {
        isMouseLPressed = true;
    }
    else if(sf::Event::MouseButtonReleased && argEvent.mouseButton.button == sf::Mouse::Left)
    {
        isMouseLPressed = false;
    }
    //mouse R button pressed
    else if(sf::Mouse::isButtonPressed(sf::Mouse::Right) && !isMouseRPressed)
    {
        isMouseRPressed = true;
    }
    else if(sf::Event::MouseButtonReleased && argEvent.mouseButton.button == sf::Mouse::Right)
    {
        isMouseRPressed = false;
    }
    else
        ;
}


///GameCollisions
void Game::gameCollisions(Collisions& argCollisions)
{
    //PLAYER-ENEMY: collision detection every 10 frames
    if(player.getFrameCounter() % 10 == 0)
    {
        //player-enemy collison detection and resolution
        argCollisions.playerEnemyCollision(*levelManager.getCurrentLevel());

        //if player has no more lives, game over message and return to main menu
        if(player.getLives() == 0)
        {
            //pause game
            refGameState.setPaused(true);
            refGameState.setPlay(false);
            //update message
            gameUI.updateMessageGameOver(countdown);
        }
        //if player lost life: pause game and get ready message
        else if(!player.getIsAlive())
        {
            //pause game
            refGameState.setPaused(true);
            refGameState.setPlay(false);
            //update message
            gameUI.updateMessageGetReady(countdown);
        }
        else
            ;
    }
    else
        ;

    //PLAYER-COLLECTIBLES: when player in middle of tile
    unsigned short _positionX = (unsigned short)player.getPosition().x - 10;   //10 is offset for better calculation
    unsigned short _positionY = (unsigned short)player.getPosition().y - 15;   //15 is offset for better calculation
    if(_positionX % 50 == 0 && _positionY % 50 == 0)
    {
        //player-collectibles collision detection and resolution
        argCollisions.playerCollectibles(*levelManager.getCurrentLevel());

        //check if all collectibles eaten, if yes- level completed, next level
        if(levelManager.getCurrentLevel()->checkIfLevelCompleted())
        {

            //pause game
            refGameState.setPaused(true);
            refGameState.setPlay(false);

             //if less then level 2(level 2 is at this stage the last level)
            if(levelManager.getCurrLevel() < maxLevel)
                //update UI message to 'Level Completed' + countdown 5 seconds(start value of countdown)
                gameUI.updateMessageLevelCompleted(countdown);
            //if level 2 finished, end game message
            else
                //update end game message "CONGRATULATIONS!!! GAME COMPLETED", and return to Main Menu
                gameUI.updateMessageGameFinished(countdown);
        }
    }
    else
        ;
}


///Update
void Game::update(sf::Time argElapsedTime)
{
    //player
    player.update(argElapsedTime);
    //enemy
    levelManager.getCurrentLevel()->update(argElapsedTime);
}


///Render
void Game::render(sf::RenderWindow& argWindow)
{
    argWindow.clear(sf::Color::Black);

    //enemies
    if(levelManager.getCurrentLevel() != nullptr)
    {
        levelManager.getCurrentLevel()->render(argWindow);
    }
    else
        ;
    //player
    argWindow.draw(player.getPlayerSprt());
    //gameUI
    gameUI.render(argWindow);

    argWindow.display();
}


///MessageUI
void Game::messageUI()
{
    //if frame counter = 60, reset frame counter and decrement countdown
    if(frameCounter == 60)
    {
        frameCounter = 0;
        --countdown;

        //if player has no more lives, "GAME OVER" and return to Main Menu
        if(player.getLives() == 0)
        {
            messageGameOver();
        }
        //if player lost life, message "Get Ready"
        else if(!player.getIsAlive())
        {
            messageGetReady();
        }
        //if last level(level 2 in this stage), message on screen "THANKS FOR PLAYING", and return to Main Menu
        else if(levelManager.getCurrLevel() == maxLevel)
        {
            messageGameComplete();
        }
        //if all collectibles eaten: message "LEVEL COMPLETED", and start next level
        else if(levelManager.getCurrentLevel()->getCollectiblesTotal() == 0)
        {
            messageLevelComplete();
        }
        //else, show message "GET READY"
        else
        {
            messageGetReady();
        }
    }
    else
        ++frameCounter;
}


///MessageGetReady
void Game::messageGetReady()
{
    //update UI countdown message on screen
    gameUI.updateMessageGetReady(countdown);

    //if countdwon 0, start next level
    if(countdown == 0)
    {
        //reset countdown to default value
        countdown = 5;

        //if player lost life, set player to alive
        if(!player.getIsAlive())
        {
            //restart player
            player.restart();
            //enemies restart
            for(Enemy& i: levelManager.getCurrentLevel()->getEnemies())
            {
                i.restart();
            }
        }
        else
            ;

        //set game state to play
        refGameState.setPaused(false);
        refGameState.setPlay(true);
    }
    else
        ;
}


///MessageLevelComplete
void Game::messageLevelComplete()
{
    //update UI countdown message on screen
    gameUI.updateMessageLevelCompleted(countdown);

    //if countdwon 0, start next level
    if(countdown == 0)
    {
        //reset countdown to default value
        countdown = 5;

        //next level
        levelManager.nextLevel();
        //update UI level value
        gameUI.updateLevel(levelManager.getCurrLevel());

        //set game state to play
        refGameState.setPaused(false);
        refGameState.setPlay(true);
    }
    else
        ;
}


///MessageGameComplete
void Game::messageGameComplete()
{
    //update message
    gameUI.updateMessageGameFinished(countdown);

    if(countdown == 0)
    {
        //exit to main menu
        refGameState.setGame(false);
        refGameState.setMainMenu(true);
    }
    else
        ;
}


///MessageGameOver
void Game::messageGameOver()
{
    //update message
    gameUI.updateMessageGameOver(countdown);

    if(countdown == 0)
    {
        //exit to main menu
        refGameState.setGame(false);
        refGameState.setMainMenu(true);
    }
    else
        ;
}































































