//================================================================================
// Titre : trap.cpp
// Description : Constructeur et méthode de Trap
//================================================================================

#include "trap.h"
#include "player.h"
#include "qdebug.h"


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
void Trap::tick() {
    // if (cooldownDamage > 0) {
    //     cooldownDamage--;
    // }
}

void Trap::updateTrap()
{
    if (type != Flamethrower)
        return;

    frameTickCount++;

    if (!cooldownActive) {
        if (frameTickCount >= 2) {  // change ce nombre pour ralentir/accélérer
            frameTickCount = 0;
            currentFrameTrapF++;

            if (currentFrameTrapF >= 4) {  // quand on atteint la frame 4
                currentFrameTrapF = 4;
                cooldownActive = true;
                cooldownCounter = 0;
            }
        }
    } else {
        cooldownCounter++;
        if (cooldownCounter >= cooldownDuration) {
            cooldownActive = false;
            currentFrameTrapF = 0;
        }
    }
}




bool Trap::use(QPointF playerCoordinates, Player& player)
{
    QRect playerRect(player.playerCoordinates.coordinateX, player.playerCoordinates.coordinateY, player.width, player.height);
    QRect trapRect(trapCoordinatesX, trapCoordinatesY, width, height);

    // Pas de collision → pas de dégâts
    if (!trapRect.intersects(playerRect))
        return false;

    // Flamethrower actif sauf à la frame 4
    if (type == Flamethrower) {
        if (currentFrameTrapF < 4 && cooldownDamage <= 0) {
            player.life -= damage;
            cooldownDamage = cooldownMax;  // recharge des dégâts
            qDebug() << "Dégâts subis ! PV restants :" << player.life;
            return true;
        }
    }

    // Réduction du cooldown (séparément, mais tu pourrais aussi le mettre dans updateTrap)
    if (cooldownDamage > 0)
        cooldownDamage--;

    return false;
}


void Trap::SpriteTrap(QPixmap sprite) {
    this->sprite = sprite;
}


void Trap::draw(QPainter* painter) {
    if (!sprite.isNull()) {
        painter->drawPixmap(trap, sprite);
    }
}
