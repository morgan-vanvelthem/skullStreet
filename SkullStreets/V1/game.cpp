#include "game.h"
#include "gui.h"
#include "gameover.h"
#include "winscreen.h"
#include <QDebug>
#include <QSoundEffect>

using namespace std;

#include <QDebug>

/**
 * @brief Constructeur de la classe Game
 * @param parent Objet parent (typiquement QWidget)
 * Initialise les attributs, charge la première carte, configure l'audio et démarre la boucle de jeu.
 */
Game::Game(QObject *parent)
    : QObject(parent),
    itsTimer(new QTimer(this)),
    currentLevel(0),
    itsLevelWidth(3000),
    itsLevelBottom(1800),
    itsPlayerScore(300),  ///< Score initial du joueur
    itsPlayer(nullptr),
    itsEnemy(nullptr),
    audioPlayer(new QMediaPlayer(this)),
    audioOutput(new QAudioOutput(this)),
    isGameOver(false),
    isGameWon(false)
{
    uiParent = qobject_cast<QWidget*>(parent); ///< Cast sécurisé du parent en QWidget

    itsItems = new std::vector<Item *>(); ///< Vecteur d'items collectables
    itsItems->push_back(new Item(-1, -1, None, 0, 0, 0.0)); ///< Item fictif pour éviter erreurs

    itsEnemy = new std::vector<Enemy *>();  ///< Vecteur d'ennemis

    map = new Map(":/divers/map1.txt"); ///< Chargement de la première map

    // Récupération des entités depuis la map
    itsEnemy = &(map->itsEnemys);
    itsTraps = &(map->itsTraps);
    itsObstacle = &(map->itsObstacles);
    itsPlayer = (map->itsPlayer);

    // Initialisation des propriétés du joueur
    itsPlayer->moveSpeed = 9;
    itsPlayer->PLayerkey = false;
    itsPlayer->HitBoxAtk = QRect(itsPlayer->playerCoordinates.coordinateX, itsPlayer->playerCoordinates.coordinateY, 0, 0);
    itsPlayer->ScoreDeadEnemy = 0;

    currentLevel = 1;  ///< Niveau initial

    // Configuration de l'audio
    audioPlayer = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    audioPlayer->setAudioOutput(audioOutput);
    audioPlayer->setSource(QUrl("qrc:/divers/sfx/mossySewer.mp3")); ///< Musique de fond

    int vol = SettingsManager::instance().volume(); ///< Récupère volume depuis paramètres
    audioOutput->setVolume(vol / 100.0); ///< Définit volume (0.0 à 1.0)

    audioPlayer->play(); ///< Lance la musique

    // Relance la musique automatiquement à la fin
    connect(audioPlayer, &QMediaPlayer::mediaStatusChanged, this, [=](QMediaPlayer::MediaStatus status)
            {
                if (status == QMediaPlayer::EndOfMedia)
                {
                    audioPlayer->setPosition(0);
                    audioPlayer->play();
                }
            });

    // Met à jour le volume si changé en cours de partie
    connect(&SettingsManager::instance(), &SettingsManager::volumeChanged,
            this, &Game::updateVolume);

    // Connecte la boucle principale du jeu au timer
    connect(itsTimer, &QTimer::timeout, this, &Game::gameLoop);
    itsTimer->start(50); ///< Appel toutes les 50 ms (20 FPS)
}

/**
 * @brief Met à jour le volume sonore
 * @param newVolume Nouveau volume (0-100)
 */
void Game::updateVolume(int newVolume)
{
    if (audioOutput)
        audioOutput->setVolume(newVolume / 100.0);
}

/**
 * @brief Définit l'interface graphique associée au jeu
 * @param aGui Pointeur vers l'objet GUI
 */
void Game::setGUI(GUI* aGui)
{
    gui = aGui;
}

/**
 * @brief Remplace un baril détruit par un item
 *
 * Vérifie si le joueur attaque un baril et remplace celui-ci par un item.
 * Repousse également le joueur.
 */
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
                // Sauvegarder position et type
                int barrelX = obst->obstacleCoordinatesX;
                int barrelY = obst->obstacleCoordinatesY;
                ItemType itemType = obst->contenu;

                delete obst;
                map->itsObstacles.erase(map->itsObstacles.begin() + i);

                // Ajoute item issu du baril détruit
                itsItems->push_back(new Item(barrelX, barrelY, itemType, 0, 0, 0.0));

                // Repoussement joueur après destruction baril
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

/**
 * @brief Met à jour la liste des items en fonction des collisions avec le joueur
 * @param player Référence vers le joueur
 */
void Game::updateItems(Player& player)
{
    for (size_t i = 0; i < itsItems->size();)
    {
        Item* item = itsItems->at(i);
        item->CollisionPlayer(player);  ///< Gère collision

        if (item->type == ItemType::NoItem)
        {
            delete item;
            itsItems->erase(itsItems->begin() + i);
        }
        else
        {
            ++i;
        }
    }
}

/**
 * @brief Supprime tous les ennemis, pièges et obstacles
 */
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

/**
 * @brief Passe au niveau suivant si le joueur est en collision avec une porte ouverte
 */
void Game::nextLevel()
{
    QRect playerRect(itsPlayer->playerCoordinates.coordinateX,
                     itsPlayer->playerCoordinates.coordinateY,
                     itsPlayer->width,
                     itsPlayer->height);

    for (Obstacle* obst : map->itsObstacles)
    {
        if (obst->itsType != Door) continue;

        QRect doorHitbox(obst->obstacleCoordinatesX - 20,
                         obst->obstacleCoordinatesY,
                         obst->itsWidth + 20,
                         obst->itsHeight);

        QPixmap openedPixmap(":/divers/images/spriteDoorOpened.png");
        if (obst->sprite.cacheKey() == openedPixmap.cacheKey())
        {
            if (playerRect.intersects(doorHitbox))
            {
                QString currentMapPath = map->getMapPath();
                QString nextMapPath;

                if (currentMapPath == ":/divers/map5.txt")
                {
                    nextMapPath = ":/divers/mapWin.txt";
                    if (gui && !gui->gameOverShown)
                    {
                        gui->gameOverShown = true;
                        audioPlayer->stop();

                        delete map;
                        map = nullptr;

                        if (itsEnemy)
                        {
                            for (Enemy* enemy : *itsEnemy) delete enemy;
                            itsEnemy->clear();
                            itsEnemy = nullptr;
                        }

                        QTimer::singleShot(100, this, [this]()
                                           {
                                               WinScreen* winScreen = new WinScreen(itsPlayerScore);
                                               winScreen->show();
                                               if (gui) gui->close();
                                           });

                        return;
                    }
                }
                else if (currentMapPath == ":/divers/map1.txt") nextMapPath = ":/divers/map2.txt";
                else if (currentMapPath == ":/divers/map2.txt") nextMapPath = ":/divers/map3.txt";
                else if (currentMapPath == ":/divers/map3.txt") nextMapPath = ":/divers/map4.txt";
                else if (currentMapPath == ":/divers/map4.txt") nextMapPath = ":/divers/map5.txt";

                if (!nextMapPath.isEmpty())
                {
                    Player* oldPlayer = itsPlayer;

                    resetEntities();
                    delete map;
                    map = new Map(nextMapPath);

                    // Mise à jour des entités
                    itsEnemy = &(map->itsEnemys);
                    itsTraps = &(map->itsTraps);
                    itsObstacle = &(map->itsObstacles);
                    itsPlayer = map->itsPlayer;

                    // Transfert infos joueur
                    itsPlayer->life = oldPlayer->life;
                    itsPlayer->moveSpeed = oldPlayer->moveSpeed;
                    itsPlayer->damage = oldPlayer->damage;
                    itsPlayer->HitBoxAtk = QRect(itsPlayer->playerCoordinates.coordinateX, itsPlayer->playerCoordinates.coordinateY, 0, 0);
                    itsPlayer->PLayerkey = false;

                    currentLevel++;
                }
                break;
            }
        }
    }
}

/**
 * @brief Calcule et décrémente le score du joueur dans le temps
 */
void Game::computeScore()
{
    itsPlayerScore--;
}

/**
 * @brief Boucle principale du jeu, mise à jour des entités, gestion de la victoire et défaite
 */
void Game::gameLoop()
{
    itsPlayerScore += itsPlayer->ScoreDeadEnemy;  ///< Ajout points ennemis tués
    itsPlayer->ScoreDeadEnemy = 0;

    if (currentLevel == 5 && itsEnemy && itsObstacle)
    {
        for (Enemy *enemy : *itsEnemy)
        {
            if (enemy->type == Boss && enemy->isDead)
            {
                for (Obstacle *obs : *itsObstacle)
                {
                    if (obs->obstacleCoordinatesX == 1600 && obs->obstacleCoordinatesY == 400)
                    {
                        obs->itsType = NoObstacle;  ///< Supprime mur bloquant
                    }
                }
            }
        }
    }

    if (!map || !itsPlayer) return;

    if (isGameOver)
        return;

    if (itsPlayerScore <= 0 || itsPlayer->life <= 0)
    {
        if (gui && !gui->gameOverShown)
        {
            gui->gameOverShown = true;
            audioPlayer->stop();

            delete map;
            map = nullptr;

            if (itsEnemy)
            {
                for (Enemy* enemy : *itsEnemy)
                    delete enemy;
                itsEnemy->clear();
                itsEnemy = nullptr;
            }

            QTimer::singleShot(100, this, [this]()
                               {
                                   GameOver* gameOver = new GameOver();
                                   gameOver->show();
                                   if (gui) gui->close();
                               });

            return;
        }
    }

    for (Trap* trap : *itsTraps)
    {
        trap->updateTrap();
        QPointF playerCenter = itsPlayer->player.center();
        trap->use(playerCenter, *itsPlayer, itsEnemy);
    }

    for (Enemy* enemy : *itsEnemy)
    {
        enemy->updateEnemy(itsObstacle, itsPlayer);
    }

    updateItems(*itsPlayer);        ///< Ramassage des objets
    itsPlayer->updateLives();       ///< Mise à jour visuelle des cœurs
    replaceBarilItem();             ///< Cassage baril et loot

    loopCounter++;
    if (!isGameOver && !isGameWon)
    {
        if (loopCounter >= 20)
        {
            computeScore();  ///< Décrémente le score toutes les secondes
            loopCounter = 0;
        }
    }
}

/**
 * @brief Destructeur de la classe Game
 */
Game::~Game()
{}
