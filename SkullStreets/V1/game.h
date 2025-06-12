#ifndef GAME_H
#define GAME_H

#include <QObject>
#include <QTimer>
#include <vector>
#include "player.h"
#include "enemy.h"
#include "obstacle.h"
#include "map.h"
#include <QMediaPlayer>
#include <QAudioOutput>

using namespace std;


class GUI;


class Game : public QObject {
    Q_OBJECT
public:
    explicit Game(QObject *parent = nullptr);

    QTimer *itsTimer;
    int currentLevel;
    //vector<Level> levels;
    int itsLevelWidth;
    int itsLevelBottom;
    int itsPlayerScore; // pour le score
    int loopCounter = 0; // pour compter les secondes dans le game loop
    Player *itsPlayer;
    vector<Enemy *> *itsEnemy;
    vector<Trap *> *itsTraps;
    vector<Item *> *itsItems;
    Map *map;
    bool helmetGiven = false;
    bool keyGiven = false;
    bool speedGiven = false;
    bool swordGiven = false;
    QMediaPlayer* audioPlayer;
    QAudioOutput* audioOutput;
    bool isGameOver;
    bool isGameWon;
    QWidget* uiParent = nullptr;
    GUI* gui = nullptr;


    vector<Obstacle * >* itsObstacle;
    vector<LeaderboardEntry> leaderboard;

    void resetEntities();
    void nextLevel();
    void readLeaderboard(const string& filename);
    void writeLeaderboard(const string& filename) const;
    void verifName(const vector<LeaderboardEntry>& leaderboard);
    void updateItems(Player& player);
    void replaceBarilItem();
    void computeScore(); // calcul du score
    void setGUI(GUI* aGui);
    const vector<LeaderboardEntry>& getLeaderboard() const { return leaderboard; }
    /*
    void checkTime(); // en gros quand le temps atteint 0 game over
    */

    ~Game();



public slots:
    void gameLoop();
    void updateVolume(int newVolume);



};



#endif // GAME_H
