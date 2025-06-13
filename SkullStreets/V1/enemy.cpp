#include "enemy.h"
#include "player.h"
#include <QDebug>
#include <QElapsedTimer>

using namespace std;

/**
 * @brief Constructeur de la classe Enemy
 * @param enemyCoordinates Coordonnées initiales de l'ennemi
 * @param width Largeur de l'ennemi
 * @param height Hauteur de l'ennemi
 * @param type Type d'ennemi (Enemy1, Enemy2, Enemy3)
 */
Enemy::Enemy(Coordinates enemyCoordinates, int width, int height, EnemyType type)
    : enemyCoordinates(enemyCoordinates),
    width(width),
    height(height),
    moveSpeed(4.0f),
    directionX(1),
    directionY(0),
    type(type),
    life(5),
    damage(1),
    attackCooldownMs(1000),
    isWaitingBeforeAttack(false),
    waitBeforeAttackMs(400)
{
    enemy = QRect(enemyCoordinates.coordinateX, enemyCoordinates.coordinateY, width, height);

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
        damage = 2;
        attackCooldownMs = 400;
        break;
    default:
        break;
    }

    lastAttackTimer.start();
}

/**
 * @brief Définit le comportement de l'ennemi par rapport au joueur
 * @param player Pointeur vers l'objet joueur
 */
void Enemy::behavior(Player* player)
{
    if (playerDetection.intersects(player->player))
    {
        int dx = player->player.center().x() - enemy.center().x();
        int dy = player->player.center().y() - enemy.center().y();
        int distance = std::sqrt(dx * dx + dy * dy);

        int attackRange = 50;

        if (distance <= attackRange)
        {
            if (!isWaitingBeforeAttack)
            {
                isWaitingBeforeAttack = true;
                waitBeforeAttackTimer.restart();
            }
            else
            {
                if (waitBeforeAttackTimer.elapsed() >= waitBeforeAttackMs)
                {
                    attack(player);
                    isWaitingBeforeAttack = false;
                }

                directionX = 0;
                directionY = 0;
            }
        }
        else
        {
            isWaitingBeforeAttack = false;
            directionX = (dx == 0) ? 0 : (dx > 0 ? 1 : -1);
            directionY = (dy == 0) ? 0 : (dy > 0 ? 1 : -1);
        }
    }

    enemy.translate(directionX * moveSpeed, directionY * moveSpeed);

    enemyCoordinates.coordinateX = enemy.x();
    enemyCoordinates.coordinateY = enemy.y();

    int detectionRadius = 10 * 50;
    playerDetection.moveTo(enemy.x() - detectionRadius, enemy.y() - detectionRadius);
}

/**
 * @brief Met à jour l'état de l'ennemi : IA, collisions, animations
 * @param someObstacles Pointeur vers la liste des obstacles
 * @param player Pointeur vers le joueur
 */
void Enemy::updateEnemy(std::vector<Obstacle*>* someObstacles, Player* player)
{
    if (!isDead)
    {
        if (!someObstacles || someObstacles->empty())
            return;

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
        {
            frameTick = 0;
            currentFrame = (currentFrame + 1) % 4;
        }

        int detectionRadius = 10 * 50;
        playerDetection.moveTo(enemy.x() - detectionRadius, enemy.y() - detectionRadius);
    }
}

/**
 * @brief Permet à l'ennemi d'attaquer le joueur si les conditions sont réunies
 * @param player Pointeur vers le joueur
 */
void Enemy::attack(Player* player)
{
    if (lastAttackTimer.elapsed() >= attackCooldownMs)
    {
        int distX = abs(player->player.center().x() - enemy.center().x());
        int distY = abs(player->player.center().y() - enemy.center().y());

        if (distX <= 50 && distY <= 50)
        {
            if (player->life > 0)
                player->life -= damage;

            lastAttackTimer.restart();
        }
    }
}

/**
 * @brief Dessine l'ennemi ainsi que sa zone de détection (debug)
 * @param painter Pointeur vers le QPainter utilisé pour le rendu
 */
void Enemy::draw(QPainter* painter)
{
    painter->drawPixmap(enemy, sprite);
    painter->setPen(Qt::DashLine);
    painter->drawRect(playerDetection);
}
