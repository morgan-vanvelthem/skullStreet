//================================================================================
// Titre : item.h
// Description : Détails de la classe Item
//================================================================================

#ifndef ITEM_H
#define ITEM_H

#include "player.h"
#include "typeDef.h"

class Item {
public:
    ItemType type;
    int damage;
    int health;
    float moveSpeed;
    int Ix;
    int Iy;
    QRect item;
    Item(int x , int y,ItemType type, int health, int damage, float moveSpeed);
    void use(Player& player);
    void CollisionPlayer(Player& player);
};

#endif // ITEM_H
