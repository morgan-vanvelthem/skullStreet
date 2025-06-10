//================================================================================
// Titre : item.cpp
// Description : Constructeur et méthode de Item
//================================================================================

#include "player.h"
#include <iostream>
#include <qdebug.h>
using namespace std;

#include "item.h"

Item::Item(int x , int y,ItemType type, int health, int damage, float moveSpeed): Ix(x),Iy(y),type(type), damage(damage), health(health), moveSpeed(moveSpeed) {
}


void Item::use(Player& player) {
    switch(type) {
    case ItemType::NoItem:
        cout << "You don't have any item" << endl;
        break;
    case ItemType::HealthBuff:
        damage = 0;
        moveSpeed = 0;
        health = 1;
        if (player.life == 6)
        {
            cout << "No healing needed." << endl;
            break;
        }
        player.life += health;
        cout << "You have gained" << health << " of health, you now have " << player.life << " points of health" << endl;
        health = 0;
        break;
    case ItemType::Helmet:
        damage = 0;
        moveSpeed = 0;
        player.life = 6;
        if (player.life == 6)
        {
            cout << "No healing needed." << endl;
            break;
        }
        player.life += health;
        cout << "You have gained " << health << " point of health from the helmet. You now have "
              << player.life << " points of health." << endl;
        health = 0;
        break;
    case ItemType::Sword:
        health = 0;
        damage = 2;
        moveSpeed = 0;
        if(player.damage <3)
        {
            player.damage += damage;
            cout << "You have gained " << damage << " point of damage from the sword. You now have "
                 << player.damage << " points of damage." << endl;
        }
        else
        {
            cout << "Damage max" << endl;
        }
        break;
    case ItemType::SpeedBuff:
        health = 0;
        damage = 0;
        moveSpeed = 5;
        if (player.moveSpeed < 25) {
            player.moveSpeed += moveSpeed;
            if (player.moveSpeed > 25) {
                player.moveSpeed = 25;  // Limite la vitesse à 3.0
            }
            cout << "You got faster! Your new speed is " << player.moveSpeed << endl;
        } else {
            cout << "Your speed is already at maximum." << endl;
        }
    break;
    case ItemType::Key:
        health = 0;
        damage = 0;
        moveSpeed = 0;
        cout << "You used the key" << endl;
        break;
    }

}

void Item::CollisionPlayer(Player& player) {
    if (player.player.intersects(QRect(Ix, Iy, 50, 50))) {
        qDebug() << "Collision Item";
        if(type == ItemType::Key)
        {
            player.PLayerkey = true;
        }
        this->use(player);
        // Marque l'item comme "utilisé" pour suppression
        this->type = ItemType::NoItem;
    }
}
