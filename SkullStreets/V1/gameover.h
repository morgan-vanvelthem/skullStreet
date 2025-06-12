//================================================================================
// Titre : gameover.h
// Description : Détails de la classe GameOver
//================================================================================

#ifndef GAMEOVER_H
#define GAMEOVER_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMediaPlayer>
#include <QAudioOutput>

#include <game.h>
#include <gui.h>
#include <map.h>
#include <menu.h>


class ImageButton2 : public QPushButton {
    Q_OBJECT
public:
    explicit ImageButton2(QWidget* parent = nullptr);

    void setIcons(const QString& normalPath, const QString& hoverPath);

protected:
    void enterEvent(QEnterEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    QIcon normalIcon;
    QIcon hoverIcon;
};


class GameOver : public QWidget {
    Q_OBJECT

public:
    ImageButton2* menuButton;
    ImageButton2* quitButton;
    QLabel* gameOverImage;

    explicit GameOver(QWidget* parent = nullptr);
    ~GameOver(); // Important pour arrêter la musique

    void setupButtons();
    void paintEvent(QPaintEvent *event) override;
    void applyButtonStyle(QPushButton* button, const QString& iconPath);
    QMediaPlayer* player;
    QAudioOutput* audioOutput;

public slots:
    void handleMenuClicked();
    void handleQuitClicked();
    void updateVolume(int newVolume);

};

#endif // GAMEOVER_H
