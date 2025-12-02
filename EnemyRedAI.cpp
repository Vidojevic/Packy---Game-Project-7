#include "EnemyRedAI.h"

EnemyRedAI::EnemyRedAI(std::vector<std::vector<RectComponents>>& argGridMatrix, Enemy& argRedEnemy,
                       const unsigned short argLevelNumber, const unsigned short argMaxAttackDuration, const sf::Vector2u argGuardPosition, const sf::Vector2u argBasePosition)
                       : refGridMatrix(argGridMatrix),
                         refEnemy(argRedEnemy)
{
    nextMoveDirections.reserve(100);
    currentLevel      = argLevelNumber;
    maxAttackDuration = argMaxAttackDuration;
    attackDuration    = 0;
    guardPosition     = argGuardPosition;
    basePosition      = argBasePosition;
    isAttack          = true;

    //give enemy his first directions(to stay in enemy base for a given time before hi gets out)
    startDirections();
}

EnemyRedAI::~EnemyRedAI()
{
}


///--------------------------------------------------------------------------  F U N C T I O N S  --------------------------------------------------------------------------------------------------

//GetNextMoveDirections
std::vector<std::string>& EnemyRedAI::getNextMoveDirections()
{
    return this->nextMoveDirections;
}


///ExecuteAI
void EnemyRedAI::executeAI(const sf::Vector2f argSourcePosition, const sf::Vector2f argDestinationPosition)
{
    //convert position to gridMatrix index
    sf::Vector2u _source      = findOccupiedTileIndex(argSourcePosition);
    sf::Vector2u _destination = findOccupiedTileIndex(argDestinationPosition);

  //enemy states
    //normal state
    if(refEnemy.getCurrentState() == "normal")
    {
        normalStateAI(_source, _destination);
    }
    //frighten state
    else if(refEnemy.getCurrentState() == "frighten")
    {
        frightenStateAI(_source, _destination);
    }
    //dead state
    else if(refEnemy.getCurrentState() == "dead")
    {
        deadStateAI(_source, _destination);;
    }
    else
        ;

    //find path to target
    shortestPathToTarget(_source, _destination);
    //reset grid matrix tiles to not-visited
    resetVisitedTiles();

    //if enemy in normal state: add size of current nextMoveDirections vector to attackDuration(when 50 reached, enemy return to guard position)
    if(refEnemy.getCurrentState() == "normal")
    {
        attackDuration += nextMoveDirections.size();
    }
    else
        ;
}


///ChangeDirection
const std::string EnemyRedAI::changeDirection()
{
    std::string _nextDirection = nextMoveDirections.back();
    //remove last direction element
    nextMoveDirections.pop_back();

    return _nextDirection;
}


///NormalStateAI
inline void EnemyRedAI::normalStateAI(sf::Vector2u& argSource, sf::Vector2u& argDestination)
{
    //if enemy moved 50 or more tiles, return enemy to guard position(up-right corner)
    if(attackDuration >= maxAttackDuration)
    {
        isAttack       = false;
        argDestination = guardPosition;   //up-right corner index(1,17)
    }
    else
        ;

    //when guard position reached, start guarding mode.
    if(!isAttack && argSource == guardPosition)
    {
        //set guarding directions
        guardingDirections();
        isAttack       = true;
        attackDuration = 0;
    }
    else
        ;
}


///FrightenStateAI
inline void EnemyRedAI::frightenStateAI(sf::Vector2u& argSource, sf::Vector2u& argDestination)
{
    //5 positions to flee: 4 corners and center
    sf::Vector2u _fleePositions[5] = {sf::Vector2u(1,1), sf::Vector2u(18,1), sf::Vector2u(18,17), sf::Vector2u(1,17), sf::Vector2u(8,9),};

    //generate random flee position until flee position is not current enemy position
    do
    {
        //get random index
        unsigned short _randomIndex = rand() % 5;

        //set flee destination
        argDestination = _fleePositions[_randomIndex];
    }
    while(argSource == argDestination);
}


///DeadStateAI
inline void EnemyRedAI::deadStateAI(sf::Vector2u& argSource, sf::Vector2u& argDestination)
{
    //base position
    //sf::Vector2u _basePosition(10,9);
    //source: enemy position
    //argSource = findOccupiedTileIndex(refEnemy.getPosition());

    //if enemy has reached base position, return enemy to normal state
    if(argSource == basePosition)
    {
        refEnemy.changeState("normal");
    }
    //else, set base directions
    else
    {
        //destination: base position
        argDestination = basePosition;
    }
}


///ShortestPathToTarget
void EnemyRedAI::shortestPathToTarget(sf::Vector2u argSource, sf::Vector2u argDestination)
{
    //converting unsigned to signed int. This is needed because this function takes unsigned short arguments but for BFS Left, value -1 is needed top check left border. Bad design from the beggining
    //and to change argument types for this function at this moment is a painful process.
    sf::Vector2i _source;
    _source.x = static_cast<int>(argSource.x);
    _source.y = static_cast<int>(argSource.y);

    std::queue<sf::Vector2i>    _floodFillQueue;  //Used in Breadth First Search to traverse map of neighbors. Stores tile index[][] from 2d vector gridMatrix.
    std::vector<unsigned short> _TileChild;       //Stores next avaliable tile ID(child).
    _TileChild.reserve(300);
    std::vector<unsigned short> _TileParent;      //Stores current tile ID(parent).
    _TileParent.reserve(300);
    std::vector<std::string>    _direction;       //Stores left,right,up,down direction
    _direction.reserve(300);
    unsigned short              _sourceID = refGridMatrix[argSource.x][argSource.y].id;    //Source tile ID, used in movementDirectionResolution down below as an argument.
    bool                        _pathFound = false;

    //set source tile to visited true
    refGridMatrix[_source.x][_source.y].isVisited = true;

    //BFS algorythm
    while(!_pathFound)
    {
        //left
        if((_source.y-1) == -1 || refGridMatrix[_source.x][_source.y-1].isVisited == true || refGridMatrix[_source.x][_source.y-1].walkable == 0)
            ;
        else
        {
            refGridMatrix[_source.x][_source.y-1].isVisited = true;                    //Setting neighbors boolean to visited.

            _floodFillQueue.push(sf::Vector2i(_source.x, _source.y-1));                //Queue used for BFS algorythm.
            _TileChild.push_back(refGridMatrix[_source.x][_source.y-1].id);            //If neighbour exists, put in child vector.
            _TileParent.push_back(refGridMatrix[_source.x][_source.y].id);             //If child exists, mark current tile as parent.
            _direction.push_back("left");                                                  //Add direction of the child tile.

            if(refGridMatrix[_source.x][_source.y-1].id == refGridMatrix[argDestination.x][argDestination.y].id)        //If path found, stop.
            {
                _pathFound = true;
                break;
            }
            else
                ;
        }
        //right
        if((_source.y+1) == 19 || refGridMatrix[_source.x][_source.y+1].isVisited == true || refGridMatrix[_source.x][_source.y+1].walkable == 0)
            ;
        else
        {
            refGridMatrix[_source.x][_source.y+1].isVisited = true;

            _floodFillQueue.push(sf::Vector2i(_source.x, _source.y+1));
            _TileChild.push_back(refGridMatrix[_source.x][_source.y+1].id);
            _TileParent.push_back(refGridMatrix[_source.x][_source.y].id);
            _direction.push_back("right");

           if(refGridMatrix[_source.x][_source.y+1].id == refGridMatrix[argDestination.x][argDestination.y].id)
            {
                _pathFound = true;
                break;
            }
            else
                ;
        }
        //up
        if(refGridMatrix[_source.x-1][_source.y].isVisited == true || refGridMatrix[_source.x-1][_source.y].walkable == 0)
            ;
        else
        {
            refGridMatrix[_source.x-1][_source.y].isVisited = true;

            _floodFillQueue.push(sf::Vector2i(_source.x-1, _source.y));
            _TileChild.push_back(refGridMatrix[_source.x-1][_source.y].id);
            _TileParent.push_back(refGridMatrix[_source.x][_source.y].id);
            _direction.push_back("up");

            if(refGridMatrix[_source.x-1][_source.y].id == refGridMatrix[argDestination.x][argDestination.y].id)
            {
                _pathFound = true;
                break;
            }
            else
                ;
        }
        //down
        if(refGridMatrix[_source.x+1][_source.y].isVisited == true || refGridMatrix[_source.x+1][_source.y].walkable == 0)
            ;
        else
        {
            refGridMatrix[_source.x+1][_source.y].isVisited = true;

            _floodFillQueue.push(sf::Vector2i(_source.x+1, _source.y));
            _TileChild.push_back(refGridMatrix[_source.x+1][_source.y].id);
            _TileParent.push_back(refGridMatrix[_source.x][_source.y].id);
            _direction.push_back("down");

            if(refGridMatrix[_source.x+1][_source.y].id == refGridMatrix[argDestination.x][argDestination.y].id)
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

        _source.x = _floodFillQueue.front().x;
        _source.y = _floodFillQueue.front().y;
        _floodFillQueue.pop();

    }

    //resolve movement directions to target
    movementDirectionResolution(_TileChild, _TileParent, _direction, _sourceID);
}


///MovementDirectionResolution
void EnemyRedAI::movementDirectionResolution(std::vector<unsigned short>& argChild, std::vector<unsigned short>& argParent,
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
            if(_temp == i)                                              //if parent vector index is the same as child vector index, those two tiles are child-parrent related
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
void EnemyRedAI::startDirections()
{
    std::string _directions[20] = {"left", "right", "right", "left", "left", "right", "right", "left", "left", "right",
                                   "right", "left", "left", "right", "right", "left", "left", "right", "right", "left"};

    for(unsigned short i=0; i < 20; ++i)
    {
        nextMoveDirections.push_back(_directions[i]);
    }
}


///GuardingDirections
void EnemyRedAI::guardingDirections()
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
void EnemyRedAI::guardDirectionsLevelOne()
{
    //fill nextMoveDirections vector with guarding directions
    for(unsigned short i=0; i < 3; ++i)
    {
        nextMoveDirections.emplace_back("up");
    }
    for(unsigned short i=0; i < 7; ++i)
    {
        nextMoveDirections.emplace_back("right");
    }
    for(unsigned short i=0; i < 3; ++i)
    {
        nextMoveDirections.emplace_back("down");
    }
    for(unsigned short i=0; i < 7; ++i)
    {
        nextMoveDirections.emplace_back("left");
    }
}


///GuardDirectionsLevelTwo
void EnemyRedAI::guardDirectionsLevelTwo()
{
    //fill nextMoveDirections vector with guarding directions
    for(unsigned short i=0; i < 4; ++i)
    {
        nextMoveDirections.emplace_back("down");
    }
    for(unsigned short i=0; i < 2; ++i)
    {
        nextMoveDirections.emplace_back("left");
    }
    for(unsigned short i=0; i < 4; ++i)
    {
        nextMoveDirections.emplace_back("up");
    }
    for(unsigned short i=0; i < 2; ++i)
    {
        nextMoveDirections.emplace_back("right");
    }
}


///FindOccupiedTile
const sf::Vector2u EnemyRedAI::findOccupiedTileIndex(sf::Vector2f argEntityPosition)
{
    sf::Vector2u   _tileIndex;
    unsigned short _tileSize = 50;

    _tileIndex.y = (unsigned short)(argEntityPosition.x-485) / _tileSize;
    _tileIndex.x = (unsigned short)(argEntityPosition.y-40)  / _tileSize;

    return _tileIndex;
}


///ResetVisitedTiles
void EnemyRedAI::resetVisitedTiles()
{
    for(unsigned short i=0; i < 20; ++i)
    {
        for(unsigned short j=0; j < 19; ++j)
        {
            refGridMatrix[i][j].isVisited = false;
        }
    }
}









































