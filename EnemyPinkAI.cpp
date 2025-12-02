#include "EnemyPinkAI.h"

EnemyPinkAI::EnemyPinkAI(std::vector<std::vector<RectComponents>>& argGridMatrix, Player& argPlayer, Enemy& argEnemy,
                         const unsigned short argLevelNumber, const sf::Vector2u argGuardPosition, const sf::Vector2u argBasePosition)
                         : refGridMatrix(argGridMatrix),
                           refPlayer(argPlayer),
                           refEnemy(argEnemy)
{
    nextMoveDirections.reserve(100);
    currentLevel  = argLevelNumber;
    guardPosition = argGuardPosition;
    basePosition  = argBasePosition;
    isAttack      = true;

    //give enemy his first directions(to stay in enemy base for a given time before hi gets out)
    startDirections();
}

EnemyPinkAI::~EnemyPinkAI()
{
}


///--------------------------------------------------------------------------  F U N C T I O N S  --------------------------------------------------------------------------------------------------

//GetNextMoveDirections
std::vector<std::string>& EnemyPinkAI::getNextMoveDirections()
{
    return this->nextMoveDirections;
}


///ExecuteAI
void EnemyPinkAI::executeAI(const sf::Vector2f argSourcePosition, const sf::Vector2f argDestinationPosition)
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
const std::string EnemyPinkAI::changeDirection()
{
    std::string _nextDirection = nextMoveDirections.back();
    //remove last direction element
    nextMoveDirections.pop_back();

    return _nextDirection;
}


///NormalStateAI
inline void EnemyPinkAI::normalStateAI(sf::Vector2f argSourcePosition, sf::Vector2f argDestinationPosition)
{
    //resolve position into gridMatrix index
    sf::Vector2u _source  = findOccupiedTileIndex(argSourcePosition);
    sf::Vector2u _target  = findOccupiedTileIndex(argDestinationPosition);

    //find 4th tile in front of player that is walkable. If target tile(walkable) not found at this point, return 1,1(break attack and return to scatter position-guarding mode).
    sf::Vector2u _destination = find4thTileInFrontOfTarget(_target);

    //check if source already on destionation tile
    if(_source == _destination)
    {
        isAttack     = false;
        _destination = guardPosition;
    }
    else
        ;

    //find path to target
    shortestPathToTarget(_source, _destination);
    //reset grid matrix tiles to not-visited
    resetVisitedTiles();

    //if attack breaked and guard position reached, start guarding mode.
    if(!isAttack && _source == guardPosition)
    {
        //reset isAttack to true
        isAttack = true;
        //set guarding directions
        guardingDirections();
        return;
    }
    else
        ;
}


///FrightenStateAI
inline void EnemyPinkAI::frightenStateAI(sf::Vector2f argSourcePosition, sf::Vector2f argDestinationPosition)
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
inline void EnemyPinkAI::deadStateAI(sf::Vector2f argSource, sf::Vector2f argDestination)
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


///Find4thTileInFrontOfTarget(Player)
sf::Vector2u EnemyPinkAI::find4thTileInFrontOfTarget(const sf::Vector2u argTarget)
{
    sf::Vector2u _destination;

    //if player move direction iddle
    if(refPlayer.getCurrDirection() == "iddle")
    {
        //if 4t tile is walkable, return that destination
        if(refGridMatrix[argTarget.x][argTarget.y + 4].walkable == 1)
        {
            _destination.x = argTarget.x;
            _destination.y = argTarget.y + 4;
        }
        else
        {
            //scatter: return to guarding position
            isAttack = false;
            return guardPosition;
        }
    }
    //if player move direction right
    else if(refPlayer.getCurrDirection() == "right")
    {
        //if 4th tile is walkable and is inside play area, return that destination
        if(refPlayer.getPosition().x < 1185 && refGridMatrix[argTarget.x][argTarget.y + 4].walkable == 1)
        {
            _destination.x = argTarget.x;
            _destination.y = argTarget.y + 4;
        }
        //if 4th tile outside playing area, break attack - return to scatter(guarding) position
        else
        {
            isAttack = false;
            return guardPosition;
        }
    }
    //if player move direction left
    else if(refPlayer.getCurrDirection() == "left")
    {
        //if 4th tile is walkable and is inside play area, return that destination
        if(refPlayer.getPosition().x > 735 && refGridMatrix[argTarget.x][argTarget.y - 4].walkable == 1)
        {
            _destination.x = argTarget.x;
            _destination.y = argTarget.y - 4;
        }
        //if 4th tile outside playing area, break attack - return to scatter(guarding) position
        else
        {
            isAttack = false;
            return guardPosition;
        }
    }
    //if player move direction up
    else if(refPlayer.getCurrDirection() == "up")
    {
        //if 4th tile is walkable and is inside play area, return that destination
        if(refPlayer.getPosition().y > 280 && refGridMatrix[argTarget.x - 4][argTarget.y].walkable == 1)
        {
            _destination.x = argTarget.x - 4;
            _destination.y = argTarget.y;
        }
        //if 4th tile outside playing area, break attack - return to scatter(guarding) position
        else
        {
            isAttack = false;
            return guardPosition;
        }
    }
    //if player move direction down
    else if(refPlayer.getCurrDirection() == "down")
    {
        //if 4th tile is walkable and is inside play area, return that destination
        if(refPlayer.getPosition().y < 790 && refGridMatrix[argTarget.x + 4][argTarget.y].walkable == 1)
        {
            _destination.x = argTarget.x + 4;
            _destination.y = argTarget.y;
        }
        //if 4th tile outside playing area, break attack - return to scatter(guarding) position
        else
        {
            isAttack = false;
            return guardPosition;
        }
    }
    else
        ;

    //return destination
    return _destination;
}


///ShortestPathToTarget
void EnemyPinkAI::shortestPathToTarget(sf::Vector2u argSource, sf::Vector2u argDestination)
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
void EnemyPinkAI::movementDirectionResolution(std::vector<unsigned short>& argChild, std::vector<unsigned short>& argParent,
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
}


///StartDirections
void EnemyPinkAI::startDirections()
{
    std::string _directions[12] = {"left", "left", "right", "right","left", "left",
                                   "right", "right", "left", "left", "right", "right"};

    for(unsigned short i=0; i < 12; ++i)
    {
        nextMoveDirections.push_back(_directions[i]);
    }
}


///GuardingDirections
void EnemyPinkAI::guardingDirections()
{
    //guarding positions for different level maps
    if(currentLevel == 1)
        guardDirectionsLevelOne();
    else if(currentLevel == 2)
        guardDirectionsLevelTwo();
    else
        ;
}


///GuardDirectionsLevelOne
void EnemyPinkAI::guardDirectionsLevelOne()
{
    //fill nextMoveDirections vector with guarding directions
    for(unsigned short i=0; i < 3; ++i)
    {
        nextMoveDirections.emplace_back("up");
    }
    for(unsigned short i=0; i < 7; ++i)
    {
        nextMoveDirections.emplace_back("left");
    }
    for(unsigned short i=0; i < 3; ++i)
    {
        nextMoveDirections.emplace_back("down");
    }
    for(unsigned short i=0; i < 7; ++i)
    {
        nextMoveDirections.emplace_back("right");
    }
}


///GuardDirectionsLevelTwo
void EnemyPinkAI::guardDirectionsLevelTwo()
{
    //fill nextMoveDirections vector with guarding directions
    for(unsigned short i=0; i < 5; ++i)
    {
        nextMoveDirections.emplace_back("right");
    }
    for(unsigned short i=0; i < 2; ++i)
    {
        nextMoveDirections.emplace_back("down");
    }
    for(unsigned short i=0; i < 5; ++i)
    {
        nextMoveDirections.emplace_back("left");
    }
    for(unsigned short i=0; i < 2; ++i)
    {
        nextMoveDirections.emplace_back("up");
    }
}


///FindOccupiedTile
const sf::Vector2u EnemyPinkAI::findOccupiedTileIndex(sf::Vector2f argEntityPosition)
{
    sf::Vector2u   _tileIndex;
    unsigned short _tileSize = 50;

    _tileIndex.y = (unsigned short)(argEntityPosition.x-485) / _tileSize;
    _tileIndex.x = (unsigned short)(argEntityPosition.y-40)  / _tileSize;

    return _tileIndex;
}


///ResetVisitedTiles
void EnemyPinkAI::resetVisitedTiles()
{
    for(unsigned short i=0; i < 20; ++i)
    {
        for(unsigned short j=0; j < 19; ++j)
        {
            refGridMatrix[i][j].isVisited = false;
        }
    }
}














