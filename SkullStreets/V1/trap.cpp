//================================================================================
/// @file trap.cpp
/// @brief Constructeur et méthodes de la classe Trap (piège)
///
//================================================================================

#include "trap.h"
#include "player.h"
#include "qdebug.h"

/// @brief Constructeur de Trap.
/// @param Tx Coordonnée X du piège.
/// @param Ty Coordonnée Y du piège.
/// @param height Hauteur du piège.
/// @param width Largeur du piège.
/// @param type Type du piège (enum TrapType).
/// @param damage Dégâts infligés par le piège.
/// @param cooldown Durée du cooldown entre deux dégâts.
Trap::Trap(int Tx , int Ty, int height , int width, TrapType type , int damage, int cooldown)
    : trapCoordinatesX(Tx),
    trapCoordinatesY(Ty),
    damage(damage),
    width(width),
    height(height),
    type(type),
    cooldownDamage(0),
    cooldownMax(cooldown),
    currentFrameTrapF(0),
    cooldownCounter(0),
    cooldownActive(false),
    frameTickCount(0)
{
    trap = QRect(trapCoordinatesX, trapCoordinatesY, width, height);
}

/// @brief Méthode appelée à chaque tick de jeu (actuellement inutilisée).
void Trap::tick() {
    // if (cooldownDamage > 0) {
    //     cooldownDamage--;
    // }
}

/// @brief Met à jour l'animation et le cooldown du piège.
void Trap::updateTrap()
{
    if (type == NoTrap)
        return;

    frameTickCount++;

    if (!cooldownActive) {
        if (frameTickCount >= 2) {  // ralentit l'animation
            frameTickCount = 0;

            switch (type)
            {
            case FlamethrowerLeft:
            case FlamethrowerRight:
            case FlamethrowerUp:
            case FlamethrowerDown:
                currentFrameTrapF++;
                if (currentFrameTrapF >= 4) {
                    currentFrameTrapF = 4;  // rester figé sur la dernière frame
                    cooldownActive = true;
                    cooldownCounter = 0;
                }
                break;

            case Spikes:
                currentFrameTrapS++;
                if (currentFrameTrapS >= 8) {
                    currentFrameTrapS = 1;
                    cooldownActive = true;
                    cooldownCounter = 0;
                }
                break;

            default:
                break;
            }

        }
    } else {
        cooldownCounter++;
        if (cooldownCounter >= cooldownDuration) {
            cooldownActive = false;

            // Réinitialisation aux frames de départ
            switch (type)
            {
            case FlamethrowerLeft:
            case FlamethrowerRight:
            case FlamethrowerUp:
            case FlamethrowerDown:
                currentFrameTrapF = 0;
                break;
            case Spikes:
                currentFrameTrapS = 0;
                break;
            case Trapdoor:
            case NoTrap:
                break;
            }
        }
    }
}

/// @brief Applique les dégâts du piège au joueur et aux ennemis présents.
/// @param playerCoordinates Position du joueur.
/// @param player Référence vers l'objet Player à affecter.
/// @param enemies Pointeur vers un vecteur d'ennemis.
/// @return true si des dégâts ont été infligés, false sinon.
bool Trap::use(QPointF playerCoordinates, Player& player, vector<Enemy*>* enemies)
{
    bool didDamage = false;

    QRect playerRect(player.playerCoordinates.coordinateX, player.playerCoordinates.coordinateY, player.width, player.height);
    QRect trapRect(trapCoordinatesX, trapCoordinatesY, width - 10, height - 10);

    if (cooldownDamage > 0)
    {
        cooldownDamage--;
        return false;
    }

    // Flamethrower actif (frames 0–3)
    if ((type == FlamethrowerLeft || type == FlamethrowerRight ||
         type == FlamethrowerUp || type == FlamethrowerDown) && currentFrameTrapF < 4)
    {
        if (trapRect.intersects(playerRect)) {
            player.life -= damage;
            didDamage = true;
        }

        for (Enemy* enemy : *enemies) {
            QRect enemyRect(enemy->enemyCoordinates.coordinateX, enemy->enemyCoordinates.coordinateY, enemy->width, enemy->height);
            if (trapRect.intersects(enemyRect)) {
                enemy->life -= damage;
                if(enemy->life <= 0)
                {
                    enemy->isDead = true;
                }
                didDamage = true;
            }
        }
    }

    // Spikes actifs (frames > 2)
    else if (type == Spikes && currentFrameTrapS > 2)
    {
        if (trapRect.intersects(playerRect)) {
            player.life -= damage;
            didDamage = true;
        }

        for (Enemy* enemy : *enemies) {
            QRect enemyRect(enemy->enemyCoordinates.coordinateX, enemy->enemyCoordinates.coordinateY, enemy->width, enemy->height);
            if (trapRect.intersects(enemyRect)) {
                enemy->life -= damage;
                if(enemy->life <= 0)
                {
                    enemy->isDead = true;
                }
                didDamage = true;
            }
        }
    }

    if (didDamage) {
        cooldownDamage = cooldownMax;
    }

    return didDamage;
}

/// @brief Définit le sprite utilisé pour dessiner le piège.
/// @param sprite Pixmap du sprite.
void Trap::SpriteTrap(QPixmap sprite) {
    this->sprite = sprite;
}

/// @brief Dessine le piège.
/// @param painter Pointeur vers le QPainter utilisé pour dessiner.
void Trap::draw(QPainter* painter) {
    if (!sprite.isNull()) {
        painter->drawPixmap(trap, sprite);
    }
}
