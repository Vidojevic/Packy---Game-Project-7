#include <SFML/Graphics.hpp>
#include "Level.h"
#include <fstream>
#include <iostream>

#ifndef MAPGRIDEDITOR_H
#define MAPGRIDEDITOR_H


class MapGridEditor
{
//Data members:
private:


//Function members:
public:
    void mapGridEditor(bool& argIsMouseLPressed,      //Used to set grid components to walkable and non-walkable by using mouse click. argPtrLevel is a 2d array container.
                       bool& argIsMouseRPressed,
                       Level* argPtrLevel,
                       sf::RenderWindow& argWindow);

    void writeToFile(Level* argPtrLevel);             //Writes to file tile info about walkable state(0: non-walkable, 1: walkable)


//Constructor-Destructor:
public:
    MapGridEditor() {};
    virtual ~MapGridEditor() {};
};

#endif // MAPGRIDEDITOR_H
