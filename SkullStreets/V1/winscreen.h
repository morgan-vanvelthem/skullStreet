#ifndef WINSCREEN_H
#define WINSCREEN_H

#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMediaPlayer>
#include <QAudioOutput>

#include <game.h>
#include <leaderboardscreen.h>
#include <gui.h>
#include <map.h>
#include <menu.h>


class ImageButton3 : public QPushButton {
    Q_OBJECT
public:
    explicit ImageButton3(QWidget* parent = nullptr);

    void setIcons(const QString& normalPath, const QString& hoverPath);

protected:
    void enterEvent(QEnterEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    QIcon normalIcon;
    QIcon hoverIcon;
};


class WinScreen : public QWidget {
    Q_OBJECT

public:
    ImageButton3* leaderboardButton;
    ImageButton3* menuButton;
    ImageButton3* quitButton;
    QLabel* winnerImage;

    explicit WinScreen(int finalScore, QWidget* parent = nullptr);
    ~WinScreen(); // Important pour arrêter la musique

    void setupButtons();
    void paintEvent(QPaintEvent *event) override;
    void applyButtonStyle(QPushButton* button, const QString& iconPath);
    QMediaPlayer* player;
    QAudioOutput* audioOutput;

public slots:
    void handleMenuClicked();
    void handleLeaderboardClicked();
    void handleQuitClicked();
    void updateVolume(int newVolume);

private:
    int score;
};
#endif // WINSCREEN_H
