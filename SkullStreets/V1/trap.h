#ifndef TRAP_H
#define TRAP_H

#include <QRect>
#include <QPixmap>
#include <QPainter>
#include "player.h"
#include "typeDef.h"

class Trap {
public:
    QRect trap;
    QPixmap sprite;
    int trapCoordinatesX;
    int trapCoordinatesY;

    int damage;
    int width;
    int height;
    TrapType type;

    int cooldownDamage; // éviter dégâts à l'infini
    int cooldownMax;

    // Variables animation piège
    int currentFrameTrapF = 0;
    int currentFrameTrapS = 0;
    int cooldownCounter = 0;
    bool cooldownActive = false;
    int frameTickCount = 0;
    int cooldownDuration = 50;

    Trap(int Tx, int Ty, int height, int width, TrapType type, int damage, int cooldownDamage);

    void tick();
    bool use(QPointF playerCoordinates, Player &player,vector<Enemy*>* enemies);

    // Met à jour l'animation des frames et le cooldown
    void updateTrap();

    void SpriteTrap(QPixmap sprite);
    void draw(QPainter* painter);
};

#endif // TRAP_H
