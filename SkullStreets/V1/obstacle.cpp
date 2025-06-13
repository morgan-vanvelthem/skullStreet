//================================================================================
/// \file obstacle.cpp
/// \brief Implémentation de la classe Obstacle.
///
/// Ce fichier contient le constructeur et les méthodes associées à la gestion
/// des obstacles dans le jeu, notamment leur position, taille, type et comportement.
///
//================================================================================

#include "obstacle.h"
#include "item.h"

/// \brief Constructeur de la classe Obstacle.
///
/// Initialise un obstacle avec ses coordonnées, sa taille et son type.
///
/// \param px Position X de l'obstacle.
/// \param py Position Y de l'obstacle.
/// \param height Hauteur de l'obstacle.
/// \param width Largeur de l'obstacle.
/// \param type Type d'obstacle (enum ObstacleType).
Obstacle::Obstacle(int px, int py, int height, int width, ObstacleType type)
{
    obstacleCoordinatesX = px;
    obstacleCoordinatesY = py;
    itsHeight = height;
    itsWidth = width;
    this->itsType = type; ///< Le type d'obstacle
    obstacle = QRect(obstacleCoordinatesX, obstacleCoordinatesY, itsHeight, itsWidth);
}

/// \brief Met à jour le sprite de la porte pour indiquer qu'elle est ouverte.
void Obstacle::updateDoor(){
    sprite.load(":/divers/images/spriteDoorOpened.png");
}

/// \brief Gère le butin (loot) possible d'un obstacle.
///
/// Cette méthode était prévue pour retourner un type d'objet en fonction
/// d'une probabilité de drop, mais n'est pas encore implémentée.
///
/// \return false actuellement, la méthode est commentée.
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
