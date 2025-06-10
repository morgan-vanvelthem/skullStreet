//================================================================================
// Titre : obstacle.cpp
// Description : Constructeur et méthode de Obstacle
//================================================================================

#include "obstacle.h"
#include "item.h"


Obstacle::Obstacle(int px, int py, int height, int width, ObstacleType type)
{
    obstacleCoordinatesX = px;
    obstacleCoordinatesY = py;
    itsHeight = height;
    itsWidth = width;
    this->itsType = type; // on peut ecrire this devant. A voir si ça cause probleme plus tard
    obstacle = QRect(obstacleCoordinatesX, obstacleCoordinatesY, itsHeight, itsWidth);
}


void Obstacle::updateDoor(){
    sprite.load(":/divers/images/spriteDoorOpened.png");
}

bool Obstacle::loot() {
    // if (itsType != ObstacleType::Barrel)
    //     return false;

    // uint32_t dropChance = arc4random_uniform(100); // Valeur entre 0 et 99
    // if (dropChance < 20)
    //     return ItemType::SpeedBuff;
    // else if (dropChance < 50)
    //     return ItemType::Sword;
    // else if (dropChance < 80)
    //     return ItemType::HealthBuff;
    // else
    //     return ItemType::Helmet;
    // return false;
}
