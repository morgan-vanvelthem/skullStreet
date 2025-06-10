//================================================================================
// Titre : enemy.h
// Description : Détails de la classe Enemy
//================================================================================

#ifndef ENEMY_H
#define ENEMY_H

#include <QRect>
#include <QPixmap>
#include <QPainter>
#include <vector>
#include "obstacle.h"
#include "qelapsedtimer.h"
#include "typeDef.h"
using namespace std;

class Player;  // Déclaration anticipée

class Enemy {
public:
    // --- Graphisme & affichage ---
    QRect enemy;
    QPixmap sprite;
    int currentFrame = 0;
    int frameTick = 0;

    // --- Détection & position ---
    QRect playerDetection;
    Coordinates enemyCoordinates;
    int width;
    int height;
    float moveSpeed;
    int directionX;
    int directionY;

    // --- Type & statut ---
    EnemyType type;
    bool isDead = false;

    // --- Statistiques ---
    int life;
    int damage;

    // --- Combat ---
    int attackCooldownMs;
    QElapsedTimer lastAttackTimer;

    // --- Préparation avant attaque ---
    bool isWaitingBeforeAttack = false;
    QElapsedTimer waitBeforeAttackTimer;
    int waitBeforeAttackMs = 400;  // Temps d'attente avant d'attaquer (ms)

    // --- Méthodes ---
    Enemy(Coordinates enemyCoordinates, int height, int width, EnemyType type);

    void attack(Player* player);
    void behavior(Player* player);
    void updateEnemy(vector<Obstacle*>* someObstacles, Player* player);
    void draw(QPainter* painter);

    QRect getRect() const { return enemy; }
};



#endif // ENEMY_H
