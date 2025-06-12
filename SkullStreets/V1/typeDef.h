//================================================================================
// Titre : typeDef.h
// Description : Détails des enums et struct
//================================================================================

#ifndef TYPEDEF_H
#define TYPEDEF_H
#include <string>
using namespace std;


/**
 * @struct ObstacleType
 * @brief Représente les différents types d'obstacles
 */
struct Coordinates
{
    int coordinateX;
    int coordinateY;

    Coordinates(int x, int y) : coordinateX(x), coordinateY(y) {}
};


/**
 * @struct LeaderboardEntry
 * @brief Représente les infos d'un joueur présent sur le leaderboard
 */
struct LeaderboardEntry
{
    string playerName;
    int score;
};


/**
 * @enum ObstacleType
 * @brief Représente les différents types d'obstacles
 */
enum ObstacleType
{
    Wall,
    Barrel,
    Door,
    FDoor,
    ReversedFDoor,
    Win,
    Lose,
    LeaderboardArrow,
    ReversedLeaderboardArrow,
    MenuArrow,
    EndScreenArrow,
    NoObstacle
};


/**
 * @enum EnemyType
 * @brief Représente les différents types d'ennemis
 */
enum EnemyType
{
    Enemy1,
    Enemy2,
    Enemy3,
    Boss,
    NoEnemy
};


/**
 * @enum TrapType
 * @brief Représente les différents types de pièges
 */
enum TrapType
{
    Trapdoor,
    FlamethrowerLeft,
    FlamethrowerRight,
    FlamethrowerUp,
    FlamethrowerDown,
    Spikes,
    NoTrap
};

/**
 * @enum ItemType
 * @brief Représente les différents types d'objets
 */
enum ItemType
{
    Helmet,
    HealthBuff,
    Sword,
    SpeedBuff,
    Key,
    NoItem,
    None
};

/**
 * @enum Direction
 * @brief Représente les différentes directions
 */
enum Direction
{
    Up,
    Down,
    Left,
    Right,
    NoDirection
};



#endif // TYPEDEF_H
