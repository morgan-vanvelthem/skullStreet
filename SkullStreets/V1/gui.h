//================================================================================
// Titre : gui.h
// Description : Détails de la classe Gui
//================================================================================

#ifndef GUI_H
#define GUI_H

#include "QWidget"
#include <QPainter>
#include <QKeyEvent>
#include <QTimer>
#include <qdebug.h>


class Game;
class Map;

class GUI : public QWidget{
    Q_OBJECT
public:
    Game* game;
    QTimer* timer;
    // QWidget* window; // ou QWidget
    QSet<int> keysPressed;
    Map *istMap;
    int currentFramePlayer;
    int currentDirectionPlayer;
    bool zoomEnabled;    

    void startGame();
    void drawPlayer(QPainter*);
    void drawEnemies(QPainter*);
    void drawItems(QPainter*);
    void drawObstacles(QPainter*);
    void drawTraps(QPainter*);
    void drawLevel(QPainter*);
    void drawTestitem(QPainter *);
    void drawHealthPlayer(QPainter *);
    void drawPlayerScore(QPainter *painter);
    void updateScreen();
    void DrawHitBox(QPainter *);
    bool gameOverShown = false;
    GUI(Game* aGame, QWidget *parent = nullptr);
protected :
    void paintEvent(QPaintEvent *event) override;

    void keyPressEvent(QKeyEvent * event) override;

    void keyReleaseEvent(QKeyEvent *event) override;

    void mousePressEvent(QMouseEvent* event) override;

public slots:
    void onTimeout();
};


#endif // GUI_H
