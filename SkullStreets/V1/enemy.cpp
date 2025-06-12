#include "enemy.h"
#include "player.h"
#include <QDebug>
#include <QElapsedTimer>

using namespace std;

Enemy::Enemy(Coordinates enemyCoordinates, int width, int height, EnemyType type)
    : enemyCoordinates(enemyCoordinates),
    width(width),
    height(height),

    // Mouvement
    moveSpeed(4.0f),
    directionX(1),
    directionY(0),

    // Type
    type(type),

    // Statistiques
    life(5),
    damage(1),

    // Combat
    attackCooldownMs(1000),  // 1 seconde de cooldown
    isWaitingBeforeAttack(false),
    waitBeforeAttackMs(400)  // 0.4s d'immobilisation avant l'attaque
{
    // Initialisation du rectangle de l’ennemi
    enemy = QRect(enemyCoordinates.coordinateX, enemyCoordinates.coordinateY, width, height);

    // Zone de détection du joueur (7 blocs de 50px)
    int detectionRadius = 7 * 50;
    playerDetection = QRect(
        enemy.x() - detectionRadius,
        enemy.y() - detectionRadius,
        2 * detectionRadius + width,
        2 * detectionRadius + height
        );

    switch (type)
    {
    case EnemyType::Enemy1:
        moveSpeed = 4.0f;
        life = 5;
        damage = 1;
        attackCooldownMs = 1000;
        break;
    case EnemyType::Enemy2:
        moveSpeed = 5.0f;
        life = 10;
        damage = 2;
        attackCooldownMs = 800;
        break;
    case EnemyType::Enemy3:
        moveSpeed = 6.0f;
        life = 20;
        damage = 3;
        attackCooldownMs = 400;
        break;
    default:
        break;
    }

    // Lancement du timer d'attaque
    lastAttackTimer.start();
}


void Enemy::behavior(Player* player)
{
    if (playerDetection.intersects(player->player))
    {
        // Calcul de la distance en pixels entre l'ennemi et le joueur
        int dx = player->player.center().x() - enemy.center().x();
        int dy = player->player.center().y() - enemy.center().y();
        int distance = std::sqrt(dx * dx + dy * dy);

        // Seuil de proximité pour commencer la phase d'attente avant attaque
        int attackRange = 50; // Ajuste cette valeur selon ta portée d'attaque

        if (distance <= attackRange)
        {
            // Si on n'est pas encore en attente, on démarre le timer et on bloque l'ennemi
            if (!isWaitingBeforeAttack)
            {
                isWaitingBeforeAttack = true;
                waitBeforeAttackTimer.restart();
            }
            else
            {
                // Si on est en attente, on vérifie si le temps est écoulé
                if (waitBeforeAttackTimer.elapsed() >= waitBeforeAttackMs)
                {
                    // Temps écoulé, on attaque et on remet l'état à false
                    attack(player);
                    isWaitingBeforeAttack = false;
                }
                // Sinon on ne bouge pas (immobilisation)
                directionX = 0;
                directionY = 0;
            }
        }
        else
        {
            // Si on est trop loin, on avance vers le joueur normalement
            isWaitingBeforeAttack = false;
            directionX = (dx == 0) ? 0 : (dx > 0 ? 1 : -1);
            directionY = (dy == 0) ? 0 : (dy > 0 ? 1 : -1);
        }
    }
    /*
    else
    {
        // Gérer manuellement déplacement sans le joueur à coté
        isWaitingBeforeAttack = false;
        directionX = 0;
        directionY = 0;
    }
    */

    enemy.translate(directionX * moveSpeed, directionY * moveSpeed);

    enemyCoordinates.coordinateX = enemy.x();
    enemyCoordinates.coordinateY = enemy.y();

    int detectionRadius = 10 * 50;
    playerDetection.moveTo(enemy.x() - detectionRadius, enemy.y() - detectionRadius);
}


void Enemy::updateEnemy(std::vector<Obstacle*>* someObstacles, Player* player)
{
    if(!isDead)
    {
        if (!someObstacles || someObstacles->empty())
        {
            qDebug() << "updateEnemy : obstacles est nul ou vide";
            return;
        }

        behavior(player);

        for (Obstacle* obs : *someObstacles)
        {
            if (!obs) continue;

            if (enemy.intersects(obs->getRect()))
            {
                directionX *= -1;
                directionY *= -1;
                enemy.translate(directionX * moveSpeed, directionY * moveSpeed);
                break;
            }
        }

        frameTick++;
        if (frameTick >= 2)
        { // Change de frame toutes les 10 updates
            frameTick = 0;
            currentFrame = (currentFrame + 1) % 4; // 4 frames par ligne
        }

        int detectionRadius = 10 * 50;
        playerDetection.moveTo(enemy.x() - detectionRadius, enemy.y() - detectionRadius);
    }
}

void Enemy::attack(Player* player)
{
    // Vérifie cooldown
    if (lastAttackTimer.elapsed() >= attackCooldownMs)
    {
        // Si le joueur est proche (par exemple, à moins de 50px)
        int distX = abs(player->player.center().x() - enemy.center().x());
        int distY = abs(player->player.center().y() - enemy.center().y());

        if (distX <= 50 && distY <= 50)
        {
            qDebug() << "Enemy attaque le joueur !";
            if(player->life > 0)
            {
                player->life -= damage;
            }                // Il faut que Player ait cette méthode
            lastAttackTimer.restart();
        }
    }
}

void Enemy::draw(QPainter* painter)
{
    painter->drawPixmap(enemy, sprite);
    painter->setPen(Qt::DashLine);
    painter->drawRect(playerDetection);
}
