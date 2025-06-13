//================================================================================
// Titre : player.cpp
// Description : Constructeur et méthode de Player avec hitbox réduite pour collision
//================================================================================

#include "player.h"
#include <iostream>
#include <QDebug>

using namespace std;

Player::Player(Coordinates player, int width, int height)
    : playerCoordinates(player),
    cooldown(0),
    cooldownDamage(0),
    damage(1),
    life(1),          // Exemple : 3 vies pour changer sprites
    moveSpeed(5.0f),
    width(width),
    height(height),
    direction(NoDirection)
{
    // Initialiser le QRect à la bonne position et taille (sprite complet)
    this->player = QRect(player.coordinateX, player.coordinateY, width, height);

    // Définir les marges pour réduire la hitbox (à ajuster selon le sprite)
    marginLeft = 10;
    marginRight = 15;
    marginTop = 15;
    marginBottom = 5;

    // Initialiser la hitbox (plus petite que player QRect)
    hitbox = QRect(playerCoordinates.coordinateX + marginLeft,
                   playerCoordinates.coordinateY + marginTop,
                   width - marginLeft - marginRight,
                   height - marginTop - marginBottom);

    // Charger les sprites selon les états de vie
    spriteFull = QPixmap(":/divers/perso/aveccasque/grand/aveccasque_grand.png");
    spriteMidHealth = QPixmap(":/divers/perso/sanscasque/grand/sanscasque_grand.png");
    spriteLowHealth = QPixmap(":/divers/perso/sanscasque/petit/sanscasque_petit.png");

    // Sprite initial (plein de vie)
    sprite = spriteFull;
}

void Player::move(Direction direction, std::vector<Obstacle*> someObstacles) {
    Coordinates newPosition = playerCoordinates;

    // Calcule la nouvelle position selon la direction
    switch (direction) {
    case Right:
        newPosition.coordinateX += static_cast<int>(moveSpeed);
        break;
    case Left:
        newPosition.coordinateX -= static_cast<int>(moveSpeed);
        break;
    case Up:
        newPosition.coordinateY -= static_cast<int>(moveSpeed);
        break;
    case Down:
        newPosition.coordinateY += static_cast<int>(moveSpeed);
        break;
    case NoDirection:
    default:
        break;
    }

    // Crée un QRect temporaire avec la future position (sprite complet)
    QRect futureRect(newPosition.coordinateX, newPosition.coordinateY, width, height);

    // Crée la hitbox future plus petite, à l'intérieur de futureRect
    QRect futureHitbox(futureRect.x() + marginLeft,
                       futureRect.y() + marginTop,
                       width - marginLeft - marginRight,
                       height - marginTop - marginBottom);

    const int blockSize = 50; // taille d’un bloc en pixels (ajuste selon ton jeu)
    const int activationZoneWidth = 5 * blockSize; // zone d’activation = 40 blocs avant la porte

    bool collision = false;
    for (Obstacle* obs : someObstacles) {
        QRect obstacleRect = obs->getRect();

        QRect activationZone;
        if (obs->itsType == Door && PLayerkey == true) {
            // Zone d’activation : 40 blocs avant la porte sur l’axe X
            activationZone = QRect(obstacleRect.x() - activationZoneWidth,
                                   obstacleRect.y(),
                                   obstacleRect.width() + activationZoneWidth,
                                   obstacleRect.height());
            // Si le joueur est dans la zone, on ouvre la porte
            if (futureHitbox.intersects(activationZone)) {
                obs->updateDoor();
                collision = false; // laisser passer
                continue;
            }
        }

        // Collision normale pour les autres obstacles avec la hitbox réduite
        if (futureHitbox.intersects(obstacleRect) && obs->itsType != NoObstacle) {
            collision = true;
            break;
        }
    }

    if (!collision) {
        playerCoordinates = newPosition;

        // Mise à jour de la position du sprite complet
        player.moveTo(playerCoordinates.coordinateX, playerCoordinates.coordinateY);

        // Mise à jour de la hitbox
        hitbox.moveTo(playerCoordinates.coordinateX + marginLeft,
                      playerCoordinates.coordinateY + marginTop);
    }
}


void Player::attack(std::vector<Enemy*>* enemies) {
    if (!enemies || enemies->empty())
        return;

    for (Enemy* enemy : *enemies) {
        if (!enemy)
            continue;

        if (this->HitBoxAtk.intersects(enemy->getRect())) {
            // qDebug() << "Collision attaque";
            enemy->life -= this->damage;
            // qDebug() << "Ennemi vie" << enemy->life;

            if (enemy->life <= 0) {
                enemy->life = 0;
                switch (enemy->type) {
                case EnemyType::Boss:
                    ScoreDeadEnemy = 20;
                    break;
                case EnemyType::Enemy1:
                    ScoreDeadEnemy = 1;
                    break;
                case EnemyType::Enemy2:
                    ScoreDeadEnemy = 5;
                    break;
                case EnemyType::Enemy3:
                    ScoreDeadEnemy = 10;
                    break;
                default:
                    break;
                }
                enemy->isDead = true;
                // qDebug() << "Ennemi mort";
            }
        }
    }
}



void Player::updatePlayer(Enemy* enemy) {
    // Mise à jour de la position du rectangle selon les coordonnées (sprite complet)
    player.moveTo(playerCoordinates.coordinateX, playerCoordinates.coordinateY);

    // Mise à jour de la hitbox aussi
    hitbox.moveTo(playerCoordinates.coordinateX + marginLeft,
                  playerCoordinates.coordinateY + marginTop);

    // Gestion du cooldown
    if (cooldown > 0) {
        cooldown--;
    }

    // Gestion du cooldown de subissement de dégâts
    if (cooldownDamage > 0) {
        cooldownDamage--;
    }

    // Interaction avec un ennemi
    if (enemy && hitbox.intersects(enemy->getRect())) {
        if (cooldownDamage == 0) {
            life -= 1;
            updateLives(); // Appelle la fonction reassignant le bon sprite
            if (life == 0) {
                // TODO : gérer la mort du joueur
            }
            cooldownDamage = 30;
        }
    }
}

void Player::updateLives() { // Assigne un sprite selon la vie du joueur
    switch (life) {
    case 3:
        sprite = spriteFull;
        break;
    case 2:
        sprite = spriteMidHealth;
        break;
    case 1:
        sprite = spriteLowHealth;
        break;
    default:
        break;
    }
}

void Player::SpritePlayer(QPixmap newSprite) {
    sprite = newSprite;
}
