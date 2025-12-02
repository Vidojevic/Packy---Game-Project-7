#include "EnemyBrownAI.h"

EnemyBrownAI::EnemyBrownAI(std::vector<std::vector<RectComponents>>& argGridMatrix, Player& argPlayer, Enemy& argBrownEnemy,
                           const unsigned short argCurrentLevel, const sf::Vector2u argBasePosition)
                           : refGridMatrix(argGridMatrix),
                             refPlayer(argPlayer),
                             refBrownEnemy(argBrownEnemy)
{
    nextMoveDirections.reserve(100);
    currentLevel = argCurrentLevel;
    basePosition = argBasePosition;
    isFleeMode   = false;

    //give enemy his first directions(to stay in enemy base for a given time before hi gets out)
    startDirections();
}

EnemyBrownAI::~EnemyBrownAI()
{
}


///--------------------------------------------------------------------------  F U N C T I O N S  --------------------------------------------------------------------------------------------------

//GetNextMoveDirections
std::vector<std::string>& EnemyBrownAI::getNextMoveDirections()
{
    return this->nextMoveDirections;
}


///ExecuteAI
void EnemyBrownAI::executeAI(const sf::Vector2f argSourcePosition, const sf::Vector2f argDestinationPosition)
{
  //enemy states
    //normal state
    if(refBrownEnemy.getCurrentState() == "normal")
    {
        normalStateAI(argSourcePosition, argDestinationPosition);
    }
    //frighten state
    else if(refBrownEnemy.getCurrentState() == "frighten")
    {
        frightenStateAI(argSourcePosition, argDestinationPosition);
    }
    //dead state
    else if(refBrownEnemy.getCurrentState() == "dead")
    {
        deadStateAI(argSourcePosition, argDestinationPosition);;
    }
    else
        ;
}


///ChangeDirection
const std::string EnemyBrownAI::changeDirection()
{
    //if player at 4 tile distance or less from enemy, enemy in flee mode
    if(!refBrownEnemy.getIsVulnerable() && refBrownEnemy.getIsAlive() && !isFleeMode && checkDistance())
    {
        isFleeMode = true;
        //resolve position to gridMatrix index
        sf::Vector2u _source  = findOccupiedTileIndex(refBrownEnemy.getPosition());
        sf::Vector2u _target  = findOccupiedTileIndex(refPlayer.getPosition());
        //clear direction vector
        nextMoveDirections.clear();
        //flee path
        fleePath(_source, _target);
        //find path to target
        shortestPathToTarget(_source, _target);
        //reset grid matrix tiles to not-visited after BFS
        resetVisitedTiles();
    }
    else
        ;

    //next direction
    std::string _nextDirection = nextMoveDirections.back();
    //remove last direction element
    nextMoveDirections.pop_back();

    return _nextDirection;
}


///NormalStateAI
inline void EnemyBrownAI::normalStateAI(sf::Vector2f argSourcePosition, sf::Vector2f argDestinationPosition)
{
    //if enemy in flee mode, reset
    if(isFleeMode)
    {
        isFleeMode = false;
    }
    else
        ;

    //resolve position into gridMatrix index
    sf::Vector2u _source  = findOccupiedTileIndex(argSourcePosition);
    sf::Vector2u _target  = findOccupiedTileIndex(argDestinationPosition);

    //find path to target
    shortestPathToTarget(_source, _target);
    //reset grid matrix tiles to not-visited
    resetVisitedTiles();
}


///FrightenStateAI
inline void EnemyBrownAI::frightenStateAI(sf::Vector2f argSourcePosition, sf::Vector2f argDestinationPosition)
{
    //if enemy in flee mode, reset
    if(isFleeMode)
    {
        isFleeMode = false;
    }
    else
        ;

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
inline void EnemyBrownAI::deadStateAI(sf::Vector2f argSource, sf::Vector2f argDestination)
{
    //source: enemy
    sf::Vector2u _source = findOccupiedTileIndex(refBrownEnemy.getPosition());
    //destination: player
    sf::Vector2u _destination = findOccupiedTileIndex(refPlayer.getPosition());;

    //if enemy has reached base position, return enemy to normal state
    if(_source == basePosition)
    {
        refBrownEnemy.changeState("normal");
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
void EnemyBrownAI::shortestPathToTarget(sf::Vector2u argSource, sf::Vector2u argDestination)
{
    //if player on teleport tile, change destination by 1 tile
    //left-side teleports
    if(argDestination.y == 0)
        argDestination.y = 1;
    //right-side teleports
    else if(argDestination.y == 18)
        argDestination.y = 17;
    else
        ;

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
void EnemyBrownAI::movementDirectionResolution(std::vector<unsigned short>& argChild, std::vector<unsigned short>& argParent,
                                             std::vector<std::string>&    argDirection, const unsigned short     argSourceID)
{
    unsigned short _temp  = argParent.back();    //the last parrent tile(1 tile before destination)
    unsigned short _index;

    nextMoveDirections.push_back(argDirection.back()); //storing last direction as first element.


    //populating nextMoveDirections with directions for movement
    do
    {
        _index = 0;
        for (unsigned short& i: argChild)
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
    }while (_temp != argSourceID);    //If source ID reached, exit loop
}


///StartDirections
void EnemyBrownAI::startDirections()
{
    std::string _directions[5] = {"left", "right", "right","left", "left"};

    for(unsigned short i=0; i < 5; ++i)
    {
        nextMoveDirections.push_back(_directions[i]);
    }
}



///FindOccupiedTile
const sf::Vector2u EnemyBrownAI::findOccupiedTileIndex(sf::Vector2f argEntityPosition)
{
    sf::Vector2u   _tileIndex;
    unsigned short _tileSize = 50;

    _tileIndex.y = (unsigned short) (argEntityPosition.x-485) / _tileSize;
    _tileIndex.x = (unsigned short) (argEntityPosition.y-40)  / _tileSize;

    return _tileIndex;
}


///ResetVisitedTiles
void EnemyBrownAI::resetVisitedTiles()
{
    for (unsigned short i=0; i < 20; ++i)
    {
        for (unsigned short j=0; j < 19; ++j)
        {
            refGridMatrix[i][j].isVisited = false;
        }
    }
}


///CheckDistance
const bool EnemyBrownAI::checkDistance()
{
    //Distance between enemy and player
    sf::Vector2f distance;
    distance.x = abs (refPlayer.getPosition().x - refBrownEnemy.getPosition().x);
    distance.y = abs (refPlayer.getPosition().y - refBrownEnemy.getPosition().y);

    if (distance.x < 200 && distance.y < 200)
    {
        return true;
    }
    else
        return false;
}


///FleePath
void EnemyBrownAI::fleePath(sf::Vector2u argSource, sf::Vector2u& argDestination)
{
    //if enemy in up-left corner, flee destination down-left corner
    if(argSource.x < 10 && argSource.y < 9)
    {
        argDestination = sf::Vector2u(18,1);
    }
    //if enemy in down-left corner, flee destination up-left corner
    else if(argSource.x > 9 && argSource.y < 9)
    {
        argDestination = sf::Vector2u(1,1);
    }
    //if enemy in up-right corner, flee destination down-right corner
    else if(argSource.x < 10 && argSource.y > 8)
    {
        argDestination = sf::Vector2u(18,17);
    }
    //if enemy in down-right corner, flee destination up-right corner
    else if(argSource.x > 9 && argSource.y > 8)
    {
        argDestination = sf::Vector2u(1,17);
    }
}











