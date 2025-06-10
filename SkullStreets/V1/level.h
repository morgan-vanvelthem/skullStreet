//================================================================================
// Titre : level.h
// Description : Détails de la classe Level
//================================================================================

#ifndef LEVEL_H
#define LEVEL_H

#include "QObject"
#include "map.h"


class Level {
public:
    int levelNumber;
    Map map;
    QString backgroundMusic;

    void load();
    // A voir pour le constructeur
};


#endif // LEVEL_H
