//================================================================================
// Titre : obstacle.h
// Description : Détails de la classe Obstacle
//================================================================================

#ifndef OBSTACLE_H
#define OBSTACLE_H


#include "typeDef.h"
#include "QRect"
#include "QPixmap"


class Obstacle {
public:
    QRect obstacle;
    QPixmap sprite;
    ItemType contenu = None;
    int obstacleCoordinatesX;
    int obstacleCoordinatesY;
    ObstacleType itsType;
    int itsWidth;
    int itsHeight;
    Obstacle(int px ,  int py , int height, int width, ObstacleType type);
    // void SpriteObstacle(QPixmap sprite);
    // bool lootBarrel(); // fonction déclenchée si le joueur attaque avec un barril en face
    void SpriteObstacle(QPixmap sprite);
    void updateDoor();
    bool loot();
    QRect getRect() const {return obstacle;}
};


#endif // OBSTACLE_H
