#ifndef GAMESTATE_H
#define GAMESTATE_H


class GameState
{
//Data members:
private:
    bool isMainMenu;  //Main menu.
    bool isGame;      //Game.
    bool isPlay;      //Play game.
    bool isPaused;    //Game paused.



//Function members:
public:
    const bool mainMenu()const;                     //Getter for isMainMenu.
    void       setMainMenu(const bool argState);    //Setter for isMainMenu.

    const bool game()const;                         //Getter for isGame.
    void       setGame(const bool argState);        //Setter for isGame.

    const bool play()const;                         //Getter for isPlay.
    void       setPlay(const bool argState);        //Setter for isPlay.

    const bool paused()const;                       //Getter for isPaused.
    void       setPaused(const bool argState);      //Setter for isPaused.



//Constructor-Destructor:
public:
    GameState();
    virtual ~GameState();
};

#endif // GAMESTATE_H
