//================================================================================
// Titre       : item.cpp
// Description : Constructeur et méthodes de la classe Item
//================================================================================

#include "player.h"
#include <iostream>
#include <qdebug.h>

using namespace std;

#include "item.h"

/**
 * @brief Constructeur de la classe Item.
 *
 * Initialise un item avec ses coordonnées, son type, sa santé, ses dégâts et sa vitesse de déplacement.
 *
 * @param x Position en x de l'item.
 * @param y Position en y de l'item.
 * @param type Type de l'item (ItemType).
 * @param health Quantité de santé associée à l'item.
 * @param damage Dégâts que l'item peut infliger.
 * @param moveSpeed Vitesse de déplacement donnée par l'item.
 */
Item::Item(int x , int y, ItemType type, int health, int damage, float moveSpeed)
    : type(type), damage(damage), health(health), moveSpeed(moveSpeed), Ix(x), Iy(y)
{
}

/**
 * @brief Applique l'effet de l'item sur le joueur.
 *
 * Selon le type de l'item, modifie la vie, les dégâts ou la vitesse du joueur.
 *
 * @param player Référence vers le joueur affecté par l'item.
 */
void Item::use(Player& player)
{
    switch(type)
    {
    case ItemType::NoItem:
        // Aucun effet
        break;
    case ItemType::HealthBuff:
        damage = 0;
        moveSpeed = 0;
        health = 1;
        if (player.life == 6)
        {
            // Joueur déjà à vie maximale, pas de soin appliqué
            break;
        }
        player.life += health;
        health = 0;
        break;
    case ItemType::Helmet:
        damage = 0;
        moveSpeed = 0;
        if (player.life == 3)
        {
            // Vie max atteinte, pas d'effet supplémentaire
            break;
        }
        player.life += 1;
        health = 0;
        break;
    case ItemType::Sword:
        health = 0;
        damage = 2;
        moveSpeed = 0;
        if(player.damage < 3)
        {
            player.damage += damage;
        }
        else
        {
            // Dégâts max atteints
        }
        break;
    case ItemType::SpeedBuff:
        health = 0;
        damage = 0;
        moveSpeed = 2;
        if (player.moveSpeed < 25)
        {
            player.moveSpeed += moveSpeed;
            if (player.moveSpeed > 25) {
                player.moveSpeed = 25;  // Limite la vitesse max à 25
            }
        }
        else
        {
            // Vitesse max atteinte
        }
        break;
    case ItemType::Key:
        health = 0;
        damage = 0;
        moveSpeed = 0;
        // Effet de la clé (à définir dans le jeu)
        break;
    case None:
        // Aucun item
        break;
    }
}

/**
 * @brief Gère la collision entre le joueur et l'item.
 *
 * Vérifie si la zone du joueur intersecte celle de l'item, applique l'effet et marque l'item comme utilisé.
 *
 * @param player Référence vers le joueur.
 */
void Item::CollisionPlayer(Player& player)
{
    if (player.player.intersects(QRect(Ix, Iy, 50, 50)))
    {
        if(type == ItemType::Key)
        {
            player.PLayerkey = true;
        }
        else if(type == ItemType::Sword)
        {
            player.swordGiven = true;
        }
        else if(type == ItemType::SpeedBuff)
        {
            player.speedGiven = true;
        }
        this->use(player);
        // L'item est consommé et devient inexistant
        this->type = ItemType::NoItem;
    }
}
