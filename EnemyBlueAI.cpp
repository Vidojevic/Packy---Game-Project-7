#include "EnemyBlueAI.h"

EnemyBlueAI::EnemyBlueAI(std::vector<std::vector<RectComponents>>& argGridMatrix, Player& argPlayer, Enemy& argBlueEnemy,
                         const unsigned short argCurrentLevel, const sf::Vector2u argBasePosition)
                         : refGridMatrix(argGridMatrix),
                           refPlayer(argPlayer),
                           refEnemy(argBlueEnemy)
{
    nextMoveDirections.reserve(100);
    currentLevel           = argCurrentLevel;
    basePosition           = argBasePosition;
    guardPositionLeftDown  = sf::Vector2u(18,1);
    guardPositionRightDown = sf::Vector2u(18,17);
    guardPositionLeftUp    = sf::Vector2u(1,1);
    guardPositionRightUp   = sf::Vector2u(1,17);
}

EnemyBlueAI::~EnemyBlueAI()
{
}


///--------------------------------------------------------------------------  F U N C T I O N S  --------------------------------------------------------------------------------------------------

//GetNextMoveDirections
std::vector<std::string>& EnemyBlueAI::getNextMoveDirections()
{
    return this->nextMoveDirections;
}


///ExecuteAI
void EnemyBlueAI::executeAI(const sf::Vector2f argSourcePosition, const sf::Vector2f argDestinationPosition)
{
  //enemy states
    //normal state
    if(refEnemy.getCurrentState() == "normal")
    {
        normalStateAI(argSourcePosition, argDestinationPosition);
    }
    //frighten state
    else if(refEnemy.getCurrentState() == "frighten")
    {
        frightenStateAI(argSourcePosition, argDestinationPosition);
    }
    //dead state
    else if(refEnemy.getCurrentState() == "dead")
    {
        deadStateAI(argSourcePosition, argDestinationPosition);;
    }
    else
        ;
}


///ChangeDirection
const std::string EnemyBlueAI::changeDirection()
{
    std::string _nextDirection = nextMoveDirections.back();
    //remove last direction element
    nextMoveDirections.pop_back();

    return _nextDirection;
}


///NormalStateAI
inline void EnemyBlueAI::normalStateAI(sf::Vector2f argSourcePosition, sf::Vector2f argDestinationPosition)
{
    //resolve position into gridMatrix index
    sf::Vector2u _source  = findOccupiedTileIndex(argSourcePosition);
    sf::Vector2u _target  = findOccupiedTileIndex(argDestinationPosition);

    //check if blue reached guard position. if yes start guarding
    guardDirections(_source);

    //if guarding directions given, exit function
    if(!nextMoveDirections.empty())
    {
        return;
    }
    else
        ;

    //check where the players position currently is, and according to that change blue enemy gurading area
    sf::Vector2u _destination = findGuardingArea(_target);

    //find path to target
    shortestPathToTarget(_source, _destination);
    //reset grid matrix tiles to not-visited
    resetVisitedTiles();
}


///FrightenStateAI
inline void EnemyBlueAI::frightenStateAI(sf::Vector2f argSourcePosition, sf::Vector2f argDestinationPosition)
{
    //resolve position into gridMatrix index
    sf::Vector2u _source       = findOccupiedTileIndex(argSourcePosition);
    sf::Vector2u _destination  = findOccupiedTileIndex(argDestinationPosition);

    //5 positions to flee: 4 corners and center
    sf::Vector2u _fleePositions[5] = {sf::Vector2u(1,1), sf::Vector2u(18,1), sf::Vector2u(18,17), sf::Vector2u(1,17), sf::Vector2u(8,9),};

    //generate random flee position until flee position is not current enemy position
    do
    {
        //get random index
        unsigned short _randomIndex = rand() % 5;

        //set flee destination
        _destination = _fleePositions[_randomIndex];
    }
    while(_source == _destination);

    //find path to target
    shortestPathToTarget(_source, _destination);
    //reset grid matrix tiles to not-visited
    resetVisitedTiles();
}


///DeadStateAI
inline void EnemyBlueAI::deadStateAI(sf::Vector2f argSource, sf::Vector2f argDestination)
{
    //source: enemy
    sf::Vector2u _source = findOccupiedTileIndex(refEnemy.getPosition());
    //destination: player
    sf::Vector2u _destination = findOccupiedTileIndex(refPlayer.getPosition());;

    //if enemy has reached base position, return enemy to normal state
    if(_source == basePosition)
    {
        refEnemy.changeState("normal");
    }
    //else, set base directions
    else
    {
        //destination: base position
        _destination = basePosition;
    }

    //find path to target
    shortestPathToTarget(_source, _destination);
    //reset grid matrix tiles to not-visited
    resetVisitedTiles();
}


///ShortestPathToTarget
void EnemyBlueAI::shortestPathToTarget(sf::Vector2u argSource, const sf::Vector2u argDestination)
{
    std::queue<sf::Vector2u>    _floodFillQueue;  //Used in Breadth First Search to traverse map of neighbors. Stores tile index[][] from 2d vector gridMatrix.
    std::vector<unsigned short> _TileChild;       //Stores next avaliable tile ID(child).
    _TileChild.reserve(300);
    std::vector<unsigned short> _TileParent;      //Stores current tile ID(parent).
    _TileParent.reserve(300);
    std::vector<std::string>    _direction;       //Stores left,right,up,down direction
    _direction.reserve(300);
    unsigned short              _sourceID = refGridMatrix[argSource.x][argSource.y].id;    //Source tile ID, used in movementDirectionResolution down below as an argument.
    bool                        _pathFound = false;

    //set source tile to visited true
    refGridMatrix[argSource.x][argSource.y].isVisited = true;

    //BFS algorythm
    while(!_pathFound)
    {
        //left
        if((argSource.y-1) == 0 || refGridMatrix[argSource.x][argSource.y-1].isVisited == true || refGridMatrix[argSource.x][argSource.y-1].walkable == 0)
            ;
        else
        {
            refGridMatrix[argSource.x][argSource.y-1].isVisited = true;                    //Setting neighbors boolean to visited.

            _floodFillQueue.push(sf::Vector2u(argSource.x, argSource.y-1));                //Queue used for BFS algorythm.
            _TileChild.push_back(refGridMatrix[argSource.x][argSource.y-1].id);            //If neighbour exists, put in child vector.
            _TileParent.push_back(refGridMatrix[argSource.x][argSource.y].id);             //If child exists, mark current tile as parent.
            _direction.push_back("left");                                                  //Add direction of the child tile.

            if(refGridMatrix[argSource.x][argSource.y-1].id == refGridMatrix[argDestination.x][argDestination.y].id)        //If path found, stop.
            {
                _pathFound = true;
                break;
            }
            else
                ;
        }
        //right
        if((argSource.y+1) == 18 || refGridMatrix[argSource.x][argSource.y+1].isVisited == true || refGridMatrix[argSource.x][argSource.y+1].walkable == 0)
            ;
        else
        {
            refGridMatrix[argSource.x][argSource.y+1].isVisited = true;

            _floodFillQueue.push(sf::Vector2u(argSource.x, argSource.y+1));
            _TileChild.push_back(refGridMatrix[argSource.x][argSource.y+1].id);
            _TileParent.push_back(refGridMatrix[argSource.x][argSource.y].id);
            _direction.push_back("right");

           if(refGridMatrix[argSource.x][argSource.y+1].id == refGridMatrix[argDestination.x][argDestination.y].id)
            {
                _pathFound = true;
                break;
            }
            else
                ;
        }
        //up
        if(refGridMatrix[argSource.x-1][argSource.y].isVisited == true || refGridMatrix[argSource.x-1][argSource.y].walkable == 0)
            ;
        else
        {
            refGridMatrix[argSource.x-1][argSource.y].isVisited = true;

            _floodFillQueue.push(sf::Vector2u(argSource.x-1, argSource.y));
            _TileChild.push_back(refGridMatrix[argSource.x-1][argSource.y].id);
            _TileParent.push_back(refGridMatrix[argSource.x][argSource.y].id);
            _direction.push_back("up");

            if(refGridMatrix[argSource.x-1][argSource.y].id == refGridMatrix[argDestination.x][argDestination.y].id)
            {
                _pathFound = true;
                break;
            }
            else
                ;
        }
        //down
        if(refGridMatrix[argSource.x+1][argSource.y].isVisited == true || refGridMatrix[argSource.x+1][argSource.y].walkable == 0)
            ;
        else
        {
            refGridMatrix[argSource.x+1][argSource.y].isVisited = true;

            _floodFillQueue.push(sf::Vector2u(argSource.x+1, argSource.y));
            _TileChild.push_back(refGridMatrix[argSource.x+1][argSource.y].id);
            _TileParent.push_back(refGridMatrix[argSource.x][argSource.y].id);
            _direction.push_back("down");

            if(refGridMatrix[argSource.x+1][argSource.y].id == refGridMatrix[argDestination.x][argDestination.y].id)
            {
                _pathFound = true;
                break;
            }
            else
                ;
        }

        //if this vector empty, path not found. Exit function.
        if(_floodFillQueue.empty())
        {
            _pathFound = true;
            return;
        }
        else
            ;

        argSource.x = _floodFillQueue.front().x;
        argSource.y = _floodFillQueue.front().y;
        _floodFillQueue.pop();

    }

    //resolve movement directions to target
    movementDirectionResolution(_TileChild, _TileParent, _direction, _sourceID);
}


///MovementDirectionResolution
void EnemyBlueAI::movementDirectionResolution(std::vector<unsigned short>& argChild, std::vector<unsigned short>& argParent,
                                             std::vector<std::string>&    argDirection, const unsigned short     argSourceID)
{
    unsigned short _temp  = argParent.back();    //the last parrent tile(1 tile before destination)
    unsigned short _index;

    nextMoveDirections.push_back(argDirection.back()); //storing last direction as first element.


    //populating nextMoveDirections with directions for movement
    do
    {
        _index = 0;
        for(unsigned short& i: argChild)
        {
            if(_temp == i)                                              //if parent vector index is the same with child vector index, those two tiles are child-parrent related
            {
                nextMoveDirections.push_back(argDirection[_index]);     //use that index and store direction that has also that index from vector argDirection
                _temp = argParent[_index];
                break;
            }
            else
            {
                ++_index;
                continue;
            }
        }
    }while(_temp != argSourceID);    //If source ID reached, exit loop

    //remove last element, its not needed
    //nextMoveDirections.pop_back();
}


///FindGuardingArea
sf::Vector2u EnemyBlueAI::findGuardingArea(const sf::Vector2u argPlayerGridIndex)
{
    sf::Vector2u _destination;

    //if player in left-up corner - change blue position to left-down corner
    if(argPlayerGridIndex.x < 10 && argPlayerGridIndex.y < 9)
    {
        _destination = guardPositionLeftDown;
    }
    //if player in left-down corner - change blue position to left-up corner
    else if(argPlayerGridIndex.x > 9 && argPlayerGridIndex.y < 9)
    {
        _destination = guardPositionLeftUp;
    }
    //if player in right-up corner - change blue position to right-down corner
    else if(argPlayerGridIndex.x < 10 && argPlayerGridIndex.y > 8)
    {
        _destination = guardPositionRightDown;
    }
    //if player in right-down corner - change blue position to right-up corner
    else if(argPlayerGridIndex.x > 9 && argPlayerGridIndex.y > 8)
    {
        _destination = guardPositionRightUp;
    }

    return _destination;
}


///GuardDirections
void EnemyBlueAI::guardDirections(const sf::Vector2u argBluePosIndex)
{
    //guarding positions for different level maps
    if(currentLevel == 1)
        guardDirectionsLevelOne(argBluePosIndex);
    else if(currentLevel == 2)
        guardDirectionsLevelTwo(argBluePosIndex);
    else
        ;
}


///GuardDirectionsLevelOne
void EnemyBlueAI::guardDirectionsLevelOne(const sf::Vector2u argBluePosIndex)
{
    //if blue on position index guardPositionLeftDown, give him guarding directions
    if(argBluePosIndex == guardPositionLeftDown)
    {
        //give enemy guard directions
        std::string _directionsArray[] = {"left","down","down","left","left","down","down","right","right","right","right","right","right","right","up","up","up","up"};
        for(unsigned short i=0; i < 18; ++i)
        {
            nextMoveDirections.push_back(_directionsArray[i]);
        }
    }
    //if blue on position index guardPositionLeftUp, give him guarding directions
    else if(argBluePosIndex == guardPositionLeftUp)
    {
        //give enemy guard directions
        std::string _directionsArray[] = {"left","left","up","up","up","up","up","right","right","right","down","down","down","down","down"};
        for(unsigned short i=0; i < 15; ++i)
        {
            nextMoveDirections.push_back(_directionsArray[i]);
        }
    }
    //if blue on position index guardPositionRightDown, give him guarding directions
    else if(argBluePosIndex == guardPositionRightDown)
    {
        //give enemy guard directions
        std::string _directionsArray[] = {"right","down","down","right","right","right","right","right","down","down","left","left","left","left","left","left","left","up","up","up","up"};
        for(unsigned short i=0; i < 21; ++i)
        {
            nextMoveDirections.push_back(_directionsArray[i]);
        }
    }
    //if blue on position index guardPositionRightUp, give him guarding directions
    else if(argBluePosIndex == guardPositionRightUp)
    {
        //give enemy guard directions
        std::string _directionsArray[] = {"right","right","up","up","up","up","up","left","left","left","down","down","down","down","down"};
        for(unsigned short i=0; i < 15; ++i)
        {
            nextMoveDirections.push_back(_directionsArray[i]);
        }
    }
}


///GuardDirectionsLevelTwo
void EnemyBlueAI::guardDirectionsLevelTwo(const sf::Vector2u argBluePosIndex)
{
    //if blue on position index guardPositionLeftDown, give him guarding directions
    if(argBluePosIndex == guardPositionLeftDown)
    {
        //give enemy guard directions
        std::string _directionsArray[] = {"down","down","left","left","up","up","right","right","right"};
        for(unsigned short i=0; i < 9; ++i)
        {
            nextMoveDirections.push_back(_directionsArray[i]);
        }
    }
    //if blue on position index guardPositionLeftUp, give him guarding directions
    else if(argBluePosIndex == guardPositionLeftUp)
    {
        //give enemy guard directions
        std::string _directionsArray[] = {"right","right","up","right","right","right","down","down","down","left","down","down","down","down","right"};
        for(unsigned short i=0; i < 15; ++i)
        {
            nextMoveDirections.push_back(_directionsArray[i]);
        }
    }
    //if blue on position index guardPositionRightDown, give him guarding directions
    else if(argBluePosIndex == guardPositionRightDown)
    {
        //give enemy guard directions
        std::string _directionsArray[] = {"down","down","right","right","up","up","left","left","left"};
        for(unsigned short i=0; i < 9; ++i)
        {
            nextMoveDirections.push_back(_directionsArray[i]);
        }
    }
    //if blue on position index guardPositionRightUp, give him guarding directions****
    else if(argBluePosIndex == guardPositionRightUp)
    {
        //give enemy guard directions
        std::string _directionsArray[] = {"left","down","down","left","left","left","down","down","down","down","left","left","left"};
        for(unsigned short i=0; i < 13; ++i)
        {
            nextMoveDirections.push_back(_directionsArray[i]);
        }
    }
}


///FindOccupiedTile
const sf::Vector2u EnemyBlueAI::findOccupiedTileIndex(sf::Vector2f argEntityPosition)
{
    sf::Vector2u   _tileIndex;
    unsigned short _tileSize = 50;

    _tileIndex.y = (unsigned short)(argEntityPosition.x-485) / _tileSize;
    _tileIndex.x = (unsigned short)(argEntityPosition.y-40)  / _tileSize;

    return _tileIndex;
}


///ResetVisitedTiles
void EnemyBlueAI::resetVisitedTiles()
{
    for(unsigned short i=0; i < 20; ++i)
    {
        for(unsigned short j=0; j < 19; ++j)
        {
            refGridMatrix[i][j].isVisited = false;
        }
    }
}













