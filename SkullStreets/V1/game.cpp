#include "game.h"
#include "gui.h"
#include "gameover.h"
#include "winscreen.h"
#include <QDebug>
#include <QSoundEffect>


using namespace std;

#include <QDebug>

Game::Game(QObject *parent)
    : QObject(parent),

    itsTimer(new QTimer(this)),
    currentLevel(0),
    itsLevelWidth(3000),
    itsLevelBottom(1800),
    itsPlayerScore(300),
    itsPlayer(nullptr),
    itsEnemy(nullptr),
    audioPlayer(new QMediaPlayer(this)),
    audioOutput(new QAudioOutput(this)),
    isGameOver(false),
    isGameWon(false)

{

    uiParent = qobject_cast<QWidget*>(parent); // safe cast vers QWidget
    itsItems = new std::vector<Item *>();
    itsItems->push_back(new Item(-1, -1, None, 0, 0, 0.0));

    itsEnemy = new std::vector<Enemy *>();


    map = new Map(":/divers/map1.txt"); // initial map
    itsEnemy = &(map->itsEnemys);
    itsTraps = &(map->itsTraps);
    itsObstacle = &(map->itsObstacles);

    itsPlayer = (map->itsPlayer);
    itsPlayer->moveSpeed = 9;
    itsPlayer->PLayerkey = false;
    itsPlayer->HitBoxAtk = QRect(itsPlayer->playerCoordinates.coordinateX,itsPlayer->playerCoordinates.coordinateY,0,0);
    itsPlayer->ScoreDeadEnemy = 0;

    currentLevel = 1;

    audioPlayer = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    audioPlayer->setAudioOutput(audioOutput);
    audioPlayer->setSource(QUrl("qrc:/divers/sfx/mossySewer.mp3"));

    int vol = SettingsManager::instance().volume();
    audioOutput->setVolume(vol / 100.0);

    audioPlayer->play();

    connect(audioPlayer, &QMediaPlayer::mediaStatusChanged, this, [=](QMediaPlayer::MediaStatus status)
            {
        if (status == QMediaPlayer::EndOfMedia)
        {
            audioPlayer->setPosition(0);
            audioPlayer->play();
        }
    });

    connect(&SettingsManager::instance(), &SettingsManager::volumeChanged,
            this, &Game::updateVolume);





    connect(itsTimer, &QTimer::timeout, this, &Game::gameLoop);
    itsTimer->start(50);

}

void Game::updateVolume(int newVolume)
{
    if (audioOutput)
        audioOutput->setVolume(newVolume / 100.0);
}


void Game::setGUI(GUI* aGui)
{
    gui = aGui;
}

void Game::replaceBarilItem()
{

    if (!map || map->itsObstacles.empty() || !itsPlayer) return;

    QRect playerRect(itsPlayer->playerCoordinates.coordinateX,
                     itsPlayer->playerCoordinates.coordinateY,
                     itsPlayer->width,
                     itsPlayer->height);

    for (size_t i = 0; i < map->itsObstacles.size(); ++i)
    {
        Obstacle* obst = map->itsObstacles[i];
        if (!obst) continue;

        if (obst->itsType == Barrel)
        {
            QRect barrelRect(obst->obstacleCoordinatesX - 10,
                             obst->obstacleCoordinatesY - 10,
                             obst->itsWidth + 20,
                             obst->itsHeight + 20);

            if (itsPlayer->HitBoxAtk.intersects(barrelRect))
            {
                // Sauvegarder la position du baril avant suppression
                int barrelX = obst->obstacleCoordinatesX;
                int barrelY = obst->obstacleCoordinatesY;

                ItemType itemType = obst->contenu;

                // Supprimer le baril
                delete obst;
                map->itsObstacles.erase(map->itsObstacles.begin() + i);

                // Même si c'est None ou NoItem, on crée l'item (il sera ignoré après collision si besoin)
                itsItems->push_back(new Item(barrelX, barrelY, itemType, 0, 0, 0.0));


                // Repousser le joueur
                const int pushAmount = 15;
                switch (itsPlayer->direction)
                {
                case Left:
                    itsPlayer->playerCoordinates.coordinateX += pushAmount;
                    break;
                case Right:
                    itsPlayer->playerCoordinates.coordinateX -= pushAmount;
                    break;
                case Up:
                    itsPlayer->playerCoordinates.coordinateY += pushAmount;
                    break;
                case Down:
                    itsPlayer->playerCoordinates.coordinateY -= pushAmount;
                    break;
                default:
                    break;
                }

                itsPlayer->player.moveTo(itsPlayer->playerCoordinates.coordinateX,
                                         itsPlayer->playerCoordinates.coordinateY);
                break;
            }
        }
    }
}




void Game::updateItems(Player& player)
{
    for (size_t i = 0; i < itsItems->size(); /* pas d'incrément ici */)
    {
        Item* item = itsItems->at(i);
        item->CollisionPlayer(player);

        if (item->type == ItemType::NoItem)
        {
            delete item;
            itsItems->erase(itsItems->begin() + i);
            // Pas d'incrément, car on a supprimé l'élément courant, les suivants décalent à gauche
        }
        else
        {
            ++i; // On incrémente seulement si on n'a pas supprimé
        }
    }
}

void Game::resetEntities()
{
    if (itsEnemy)
    {
        for (Enemy* e : *itsEnemy) delete e;
        itsEnemy->clear();
    }
    if (itsTraps)
    {
        for (Trap* t : *itsTraps) delete t;
        itsTraps->clear();
    }
    if (itsObstacle)
    {
        for (Obstacle* o : *itsObstacle) delete o;
        itsObstacle->clear();
    }
}



void Game::nextLevel()
{
    QRect playerRect(itsPlayer->playerCoordinates.coordinateX,
                     itsPlayer->playerCoordinates.coordinateY,
                     itsPlayer->width,
                     itsPlayer->height);

    for (Obstacle* obst : map->itsObstacles)
    {
        if (obst->itsType != Door)
            continue;

        int extraWidthLeft = 20;
        QRect doorHitbox(obst->obstacleCoordinatesX - extraWidthLeft,
                         obst->obstacleCoordinatesY,
                         obst->itsWidth + extraWidthLeft,
                         obst->itsHeight);

        QPixmap openedPixmap(":/divers/images/spriteDoorOpened.png");
        if (obst->sprite.cacheKey() == openedPixmap.cacheKey())
        {
            if (playerRect.intersects(doorHitbox))
            {

                QString currentMapPath = map->getMapPath();
                QString nextMapPath;

                 if (currentMapPath == ":/divers/map1.txt")
                     nextMapPath = ":/divers/map2.txt";
                 else if (currentMapPath == ":/divers/map2.txt")
                     nextMapPath = ":/divers/map3.txt";
                 else if (currentMapPath == ":/divers/map3.txt")
                     nextMapPath = ":/divers/map4.txt";
                 else if (currentMapPath == ":/divers/map4.txt")
                    nextMapPath = ":/divers/map5.txt";
                else if (currentMapPath == ":/divers/map5.txt")
                {
                    nextMapPath = ":/divers/mapWin.txt";
                    if (gui && !gui->gameOverShown)
                    {
                        gui->gameOverShown = true;

                        audioPlayer->stop();

                        //qDebug() << "Début destruction map";
                        if (map)
                        {
                            delete map;
                            map = nullptr;
                        }

                        //qDebug() << "Début destruction enemies";
                        if (itsEnemy)
                        {
                            for (Enemy* enemy : *itsEnemy)
                            {
                                delete enemy;
                            }
                            itsEnemy->clear();
                            itsEnemy = nullptr;

                        }
                        // qDebug() << "Fin destruction enemies";

                        QTimer::singleShot(100, this, [this]()
                                           {
                            WinScreen* winScreen = new WinScreen(itsPlayerScore);
                            winScreen->show();
                            if (gui)
                            {
                                gui->close();  // ferme la fenêtre principale du jeu
                            }
                        });

                        return;
                    }
                }

                if (!nextMapPath.isEmpty())
                {
                    Player* oldPlayer = itsPlayer; // pour conserver les infos avant le passage niveau

                    resetEntities();
                    delete map;
                    map = new Map(nextMapPath);

                    // création dynamique
                    itsEnemy = &(map->itsEnemys);
                    itsTraps = &(map->itsTraps);
                    itsObstacle = &(map->itsObstacles);
                    itsPlayer = (map->itsPlayer);

                    // Transfert des stats importantes
                    itsPlayer->life = oldPlayer->life;
                    itsPlayer->moveSpeed = oldPlayer->moveSpeed;
                    itsPlayer->damage = oldPlayer->damage;
                    itsPlayer->HitBoxAtk = QRect(itsPlayer->playerCoordinates.coordinateX,itsPlayer->playerCoordinates.coordinateY,0,0);
                    itsPlayer->PLayerkey = false;

                    currentLevel++;
                }
                break;
            }
        }
    }
}


void Game::computeScore()
{
    itsPlayerScore--; // pour l'instant on décrémente avec le temps puisqu'on a pas les ennemis
}



void Game::gameLoop()
{
    itsPlayerScore += itsPlayer->ScoreDeadEnemy;
    itsPlayer->ScoreDeadEnemy = 0;
    if (currentLevel == 5 && itsEnemy && itsObstacle)
    {
        for (Enemy *enemy : *itsEnemy)
        {
            if (!enemy) continue; // sécurité

            if (enemy->type == Boss && enemy->isDead)
            {
                for (Obstacle *obs : *itsObstacle)
                {
                    if (!obs) continue; // sécurité

                    int x = 1600;
                    int y = 400;

                    if (obs->obstacleCoordinatesX == x && obs->obstacleCoordinatesY == y)
                    {
                        obs->itsType = NoObstacle;
                    }
                }
            }
        }
    }

    if (!map || !itsPlayer) return;

    if (isGameOver)
    {
        // gérer une collision avec l'obstacle LeaderboardTP
        // si une collision s'effectue, téléporter l'utilisateur dans la salle Leaderboard et mettre TRUE le booléen
        return;
    }

    if (itsPlayerScore <= 0 || itsPlayer->life <= 0)
    {
        if (gui && !gui->gameOverShown)
        {
            gui->gameOverShown = true;

            audioPlayer->stop();

            // qDebug() << "Début destruction map";
            if (map)
            {
                delete map;
                map = nullptr;
            }

            // qDebug() << "Début destruction enemies";
            if (itsEnemy)
            {
                for (Enemy* enemy : *itsEnemy)
                {
                    if (enemy) delete enemy;
                }
                itsEnemy->clear();
                itsEnemy = nullptr;

            }
            // qDebug() << "Fin destruction enemies";

            QTimer::singleShot(100, this, [this]()
                               {
                GameOver* gameOver = new GameOver();
                gameOver->show();
                if (gui)
                {
                    gui->close();  // ferme la fenêtre principale du jeu
                }
            });

            return;
        }
    }


    for (Trap* trap : *itsTraps)
    {
        trap->updateTrap();  // décrémente le cooldown

        // Vérifie si le piège doit faire des dégâts
        QPointF playerCenter = itsPlayer->player.center();
        trap->use(playerCenter, *itsPlayer,itsEnemy);
    }
    for (Enemy* enemy : *itsEnemy)
    {
        enemy->updateEnemy(itsObstacle, itsPlayer);
    }
    updateItems(*itsPlayer);

    itsPlayer->updateLives();

    replaceBarilItem();



    loopCounter++;
    if (!isGameOver and !isGameWon)
    {
        if (loopCounter >= 20)
        { // toutes les 1 seconde (10 x 100ms)
            computeScore();
            loopCounter = 0;
        }
    }
}

Game::~Game()
{}
