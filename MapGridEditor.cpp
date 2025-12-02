#include "MapGridEditor.h"

/*MapGridEditor::MapGridEditor()
{
}

MapGridEditor::~MapGridEditor()
{
}*/


///--------------------------------------------------------------------------  F U N C T I O N S  --------------------------------------------------------------------------------------------------

///MapGridEditor
void MapGridEditor::mapGridEditor(bool& argIsMouseLPressed, bool& argIsMouseRPressed, Level* argPtrLevel, sf::RenderWindow& argWindow)
{
    //left mouse button
    if(argIsMouseLPressed)
    {
        argIsMouseLPressed = false;

        //mouse position
        sf::Vector2i mousePos(sf::Mouse::getPosition(argWindow));         //Taking mouse position relative to view window.
        sf::Vector2f worldPos = argWindow.mapPixelToCoords(mousePos);     //Converting mouse position to coordinates relative to world.

        //2d array loop
        for(unsigned short i=0; i < 20; ++i)
        {
            for(unsigned short j=0; j < 19; ++j)
            {
                if(argPtrLevel->getGridMatrixElement(i,j).rect.getGlobalBounds().contains(worldPos))
                {
                    argPtrLevel->getGridMatrixElement(i,j).walkable = 0;                          //set this tile(rect) to not-walkable.
                    argPtrLevel->getGridMatrixElement(i,j).rect.setFillColor(sf::Color::Green);   //make selected tile color green.
                }
                else
                    ;
            }
        }
    }
    //right mouse button
    else if(argIsMouseRPressed)
    {
        argIsMouseRPressed = false;

        //mouse position
        sf::Vector2i mousePos(sf::Mouse::getPosition(argWindow));         //Taking mouse position relative to view window.
        sf::Vector2f worldPos = argWindow.mapPixelToCoords(mousePos);     //Converting mouse position to coordinates relative to world.

        //2d array loop
        for(unsigned short i=0; i < 20; ++i)
        {
            for(unsigned short j=0; j < 19; ++j)
            {
                if(argPtrLevel->getGridMatrixElement(i,j).rect.getGlobalBounds().contains(worldPos))
                {
                    argPtrLevel->getGridMatrixElement(i,j).walkable = 1;                                //set this tile(rect) to walkable.
                    argPtrLevel->getGridMatrixElement(i,j).rect.setFillColor(sf::Color::Transparent);   //make selected tile transparent.
                    argPtrLevel->getGridMatrixElement(i,j).rect.setOutlineColor(sf::Color::Green);
                    argPtrLevel->getGridMatrixElement(i,j).rect.setOutlineThickness(1);
                }
                else
                    ;
            }
        }
    }
    //if enter pressed, write all info to file
    else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Enter))
    {
        writeToFile(argPtrLevel);
    }
    else
        ;
}


///WriteToFile
void MapGridEditor::writeToFile(Level* argPtrLevel)
{
    //output file
    std::ofstream outFile("assets/levels/walkableTilesLevel2.txt");

    if(!outFile.is_open())
    {
        std::cerr << "Error opening file!" << "\n";
    }
    else
    {
        //write to file complete map grid walkable state value(all tiles from 2d array)
        for(unsigned short i=0; i < 20; ++i)
        {
            for(unsigned short j=0; j < 19; ++j)
            {
                outFile << argPtrLevel->getGridMatrixElement(i,j).walkable << " ";
            }

            //new line
            outFile << "\n";
        }

        outFile.close();
    }
}
















