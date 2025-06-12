//================================================================================
// Titre : player.h
// Description : Détails de la classe Player
//================================================================================

#ifndef PLAYER_H
#define PLAYER_H

#include "QRect"
#include "QPainter"
#include "typeDef.h"
#include <vector>
#include "enemy.h"

using namespace std;

class Player {
public:
    QRect player;
    QRect HitBoxAtk;
    QPixmap sprite, spriteFull, spriteMidHealth, spriteLowHealth;
    Coordinates playerCoordinates;
    int cooldown;
    int cooldownDamage; // Permet d'éviter des degats a l'infini
    int damage;
    int life;
    float moveSpeed;
    int width;
    int height;
    bool PLayerkey = false;
    bool helmetGiven = false;
    bool speedGiven = false;
    bool swordGiven = false;
    Direction direction;
    QRect hitbox;      // Hitbox réduite pour collision
    int ScoreDeadEnemy = 0;

    int marginLeft;    // Marges pour réduire la hitbox
    int marginRight;
    int marginTop;
    int marginBottom;

    void move(Direction direction, vector<Obstacle*> someObstacles);
    void attack(vector<Enemy*>* enemies);
    void updatePlayer(Enemy* enemy);
    void SpritePlayer(QPixmap sprite);
    void updateLives();
    Player(Coordinates playerCoordinates, int width, int height);

};


#endif // PLAYER_H
