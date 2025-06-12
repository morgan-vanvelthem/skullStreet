//================================================================================
// Titre : map.h
// Description : Détails de la classe Map
//================================================================================

#ifndef MAP_H
#define MAP_H

#include "item.h"
#include "obstacle.h"
#include "player.h"
#include "trap.h"
#include "enemy.h"

using namespace std;


class Map
{
public:
    Map(const QString& filePath); // constructeur

    int nbObstacles;
    int nbItems;
    int nbTrap;
    int nbEnemys;
    QString currentMapPath;
    QString itemStr ;

    vector<Obstacle*> itsObstacles;
    vector<Item*> itsItems;
    vector<Trap*> itsTraps;
    vector<Enemy*> itsEnemys;
    Player* itsPlayer;

    void initMapFromFile(const QString& filePath);
    // A voir pour le constructeur

    QString getMapPath() { return currentMapPath; }
};

#endif // MAP_H
