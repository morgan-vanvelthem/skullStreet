    //================================================================================
// Titre : map.cpp
// Description : Constructeur et méthode de Map
//================================================================================

#include "map.h"
#include <QFile>
#include <QTextStream>

Map::Map(const QString& filePath)
{
    nbObstacles = 0;
    nbItems = 0;
    nbTrap = 0;
    nbEnemys = 0;

    itsPlayer = nullptr;

    currentMapPath = filePath;
    initMapFromFile(filePath);
}

void Map::initMapFromFile(const QString& filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qWarning("Impossible d'ouvrir le fichier de carte.");
        return;
    }

    QTextStream in(&file);
    while (!in.atEnd())
    {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        QStringList tokens = line.split(' ');
        if (tokens.size() < 3) continue;


        QString id = tokens[0];
        int x = tokens[1].toInt();
        int y = tokens[2].toInt();

        if (id == "Wall")
        {
            Obstacle* obs = new Obstacle(x, y, 100, 100, Wall);
            itsObstacles.push_back(obs);
            nbObstacles++;
        }
        else if (id == "Barrel")
        {
            ItemType item = None;
            if (tokens.size() >= 4)
            {
                itemStr = tokens[3];

                if (itemStr == "Helmet") item = Helmet;
                else if (itemStr == "HealthBuff") item = HealthBuff;
                else if (itemStr == "Key") item = Key;
                else if (itemStr == "Sword") item = Sword;
                else if (itemStr == "SpeedBuff") item = SpeedBuff;
                else item = None; // Inconnu ou vide
            }

            Obstacle* obs = new Obstacle(x, y, 50, 50, Barrel);
            obs->contenu = item;
            itsObstacles.push_back(obs);
            nbObstacles++;
        }
        else if (id == "Door")
        {
            Obstacle* obs = new Obstacle(x, y, 100, 200, Door);
            obs->sprite.load(":/divers/images/spriteDoorClosed.png");
            itsObstacles.push_back(obs);
            nbObstacles++;
        }
        else if (id == "FDoor")
        {
            Obstacle* obs = new Obstacle(x, y, 100, 200, FDoor);
            obs->sprite.load(":/divers/images/spriteFinalDoorOpened.png");
            itsObstacles.push_back(obs);
            nbObstacles++;
        }
        else if (id == "ReversedFDoor")
        {
            Obstacle* obs = new Obstacle(x, y, 100, 200, ReversedFDoor);
            obs->sprite.load(":/divers/images/spriteFinalReversedDoorOpened.png");
            itsObstacles.push_back(obs);
            nbObstacles++;
        }
        else if (id == "LeaderboardArrow")
        {
            Obstacle* obs = new Obstacle(x, y, 0, 0, LeaderboardArrow);
            obs->sprite.load(":/divers/gameOverWin/LeaderboardText.png");
            itsObstacles.push_back(obs);
            nbObstacles++;
        }
        else if (id == "ReversedLeaderboardArrow")
        {
            Obstacle* obs = new Obstacle(x, y, 0, 0, ReversedLeaderboardArrow);
            obs->sprite.load(":/divers/gameOverWin/LeaderboardText.png");
            itsObstacles.push_back(obs);
            nbObstacles++;
        }
        else if (id == "MenuArrow")
        {
            Obstacle* obs = new Obstacle(x, y, 0, 0, MenuArrow);
            obs->sprite.load(":/divers/gameOverWin/MenuArrow.png");
            itsObstacles.push_back(obs);
            nbObstacles++;
        }
        else if (id == "EndScreenArrow")
        {
            Obstacle* obs = new Obstacle(x, y, 0, 0, EndScreenArrow);
            obs->sprite.load(":/divers/gameOverWin/EndScreenArrow.png");
            itsObstacles.push_back(obs);
            nbObstacles++;
        }
        else if (id == "Win")
        {
            Obstacle* obs = new Obstacle(x, y, 0, 0, Win);
            obs->sprite.load(":/divers/gameOverWin/YouWin.png");
            itsObstacles.push_back(obs);
            nbObstacles++;
        }
        else if (id == "NoObstacle")
        {
            Obstacle* obs = new Obstacle(x, y, 0, 0, NoObstacle);
            itsObstacles.push_back(obs);
            nbObstacles++;
        }
        // ----- ENEMY -----
        else if (id == "Enemy1")
        {
            Enemy* e = new Enemy({x, y}, 16, 22, Enemy1);
            itsEnemys.push_back(e);
            nbEnemys++;
        }
        else if (id == "Enemy2")
        {
            Enemy* e = new Enemy({x, y}, 16, 22, Enemy2);
            itsEnemys.push_back(e);
            nbEnemys++;
        }
        else if (id == "Enemy3")
        {
            Enemy* e = new Enemy({x, y}, 16, 22, Enemy3);
            itsEnemys.push_back(e);
            nbEnemys++;
        }
        else if (id == "Boss")
        {
            Enemy* e = new Enemy({x, y}, 50, 50, Boss);
            e->damage = 3;
            e->life = 30;
            itsEnemys.push_back(e);
            nbEnemys++;
        }
        // ----- TRAPS -----
        else if (id == "Spikes")
        {
            Trap* t = new Trap(x, y, 30, 40, Spikes, 1, 15);
            itsTraps.push_back(t);
            nbTrap++;
        }
        else if (id == "FlamethrowerLeft")
        {
            Trap* t = new Trap(x, y, 100, 100, FlamethrowerLeft, 1, 8);
            itsTraps.push_back(t);
            nbTrap++;
        }
        else if (id == "FlamethrowerRight")
        {
            Trap* t = new Trap(x, y, 100, 100, FlamethrowerRight, 1, 8);
            itsTraps.push_back(t);
            nbTrap++;
        }
        else if (id == "FlamethrowerUp")
        {
            Trap* t = new Trap(x, y, 100, 100, FlamethrowerUp, 1, 8);
            itsTraps.push_back(t);
            nbTrap++;
        }
        else if (id == "FlamethrowerDown")
        {
            Trap* t = new Trap(x, y, 100, 100, FlamethrowerDown, 1, 8);
            itsTraps.push_back(t);
            nbTrap++;
        }
        else if (id == "Trapdoor")
        {
            Trap* t = new Trap(x, y, 40, 40, Trapdoor, 20, 60);
            itsTraps.push_back(t);
            nbTrap++;
        }
        else if (id == "PlayerSpawn")
        {
            Coordinates PosPlayer(x, y);
            itsPlayer = new Player(PosPlayer, 48, 66);
        }
    }

    file.close();
}

