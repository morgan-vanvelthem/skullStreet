//================================================================================
/// \file player.cpp
/// \brief Implémentation de la classe Player avec gestion de la hitbox réduite pour les collisions.
///
/// Ce fichier contient le constructeur et les méthodes principales
/// pour déplacer, attaquer et gérer la vie du joueur ainsi que les collisions.
//================================================================================

#include "player.h"
#include <iostream>
#include <QDebug>

using namespace std;

/// \brief Constructeur de la classe Player.
///
/// Initialise les coordonnées, la taille, la vitesse, la hitbox réduite et charge les sprites.
///
/// \param player Coordonnées initiales du joueur.
/// \param width Largeur du sprite du joueur.
/// \param height Hauteur du sprite du joueur.
Player::Player(Coordinates player, int width, int height)
    : playerCoordinates(player),
    cooldown(0),
    cooldownDamage(0),
    damage(1),
    life(1),          ///< Nombre de vies initial (exemple : 3 vies pour changer sprite)
    moveSpeed(5.0f),
    width(width),
    height(height),
    direction(NoDirection)
{
    // Initialiser le QRect du sprite complet
    this->player = QRect(player.coordinateX, player.coordinateY, width, height);

    // Marges pour réduire la hitbox interne au sprite
    marginLeft = 10;
    marginRight = 15;
    marginTop = 15;
    marginBottom = 5;

    // Initialisation de la hitbox réduite
    hitbox = QRect(playerCoordinates.coordinateX + marginLeft,
                   playerCoordinates.coordinateY + marginTop,
                   width - marginLeft - marginRight,
                   height - marginTop - marginBottom);

    // Chargement des sprites selon l'état de vie
    spriteFull = QPixmap(":/divers/perso/aveccasque/grand/aveccasque_grand.png");
    spriteMidHealth = QPixmap(":/divers/perso/sanscasque/grand/sanscasque_grand.png");
    spriteLowHealth = QPixmap(":/divers/perso/sanscasque/petit/sanscasque_petit.png");

    // Sprite initial (plein de vie)
    sprite = spriteFull;
}

/// \brief Déplace le joueur selon la direction donnée en vérifiant les collisions.
///
/// \param direction Direction dans laquelle le joueur doit se déplacer.
/// \param someObstacles Liste des obstacles à prendre en compte pour les collisions.
void Player::move(Direction direction, std::vector<Obstacle*> someObstacles) {
    Coordinates newPosition = playerCoordinates;

    // Calcul de la nouvelle position selon la direction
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

    // Rectangle futur du sprite complet
    QRect futureRect(newPosition.coordinateX, newPosition.coordinateY, width, height);

    // Hitbox réduite pour la position future
    QRect futureHitbox(futureRect.x() + marginLeft,
                       futureRect.y() + marginTop,
                       width - marginLeft - marginRight,
                       height - marginTop - marginBottom);

    const int blockSize = 50; ///< Taille d’un bloc en pixels (à adapter)
    const int activationZoneWidth = 5 * blockSize; ///< Zone d’activation avant la porte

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
            // Ouvre la porte si le joueur est dans la zone d’activation
            if (futureHitbox.intersects(activationZone)) {
                obs->updateDoor();
                collision = false; // Laisse passer
                continue;
            }
        }

        // Vérifie collision normale avec obstacles (sauf type NoObstacle)
        if (futureHitbox.intersects(obstacleRect) && obs->itsType != NoObstacle) {
            collision = true;
            break;
        }
    }

    // Si pas de collision, mise à jour de la position et des hitboxes
    if (!collision) {
        playerCoordinates = newPosition;
        player.moveTo(playerCoordinates.coordinateX, playerCoordinates.coordinateY);
        hitbox.moveTo(playerCoordinates.coordinateX + marginLeft,
                      playerCoordinates.coordinateY + marginTop);
    }
}

/// \brief Effectue une attaque sur les ennemis présents dans la zone d'attaque.
///
/// \param enemies Pointeur vers la liste des ennemis à attaquer.
void Player::attack(std::vector<Enemy*>* enemies) {
    if (!enemies || enemies->empty())
        return;

    for (Enemy* enemy : *enemies) {
        if (!enemy)
            continue;

        // Si la hitbox d'attaque touche l'ennemi
        if (this->HitBoxAtk.intersects(enemy->getRect())) {
            enemy->life -= this->damage;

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
            }
        }
    }
}

/// \brief Met à jour l'état du joueur, notamment sa position, hitbox, cooldowns, et gestion de collisions avec un ennemi.
///
/// \param enemy Pointeur vers un ennemi à vérifier pour collision.
void Player::updatePlayer(Enemy* enemy) {
    // Mise à jour position du rectangle du joueur (sprite complet)
    player.moveTo(playerCoordinates.coordinateX, playerCoordinates.coordinateY);

    // Mise à jour de la hitbox réduite
    hitbox.moveTo(playerCoordinates.coordinateX + marginLeft,
                  playerCoordinates.coordinateY + marginTop);

    // Gestion des cooldowns
    if (cooldown > 0) {
        cooldown--;
    }
    if (cooldownDamage > 0) {
        cooldownDamage--;
    }

    // Interaction avec un ennemi (subir des dégâts)
    if (enemy && hitbox.intersects(enemy->getRect())) {
        if (cooldownDamage == 0) {
            life -= 1;
            updateLives(); // Change le sprite selon la vie restante
            if (life == 0) {
                // TODO : gérer la mort du joueur
            }
            cooldownDamage = 30; // Cooldown après dommage reçu
        }
    }
}

/// \brief Met à jour le sprite du joueur en fonction de sa vie restante.
void Player::updateLives() {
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

/// \brief Change le sprite actuel du joueur.
///
/// \param newSprite Nouveau sprite à utiliser.
void Player::SpritePlayer(QPixmap newSprite) {
    sprite = newSprite;
}
