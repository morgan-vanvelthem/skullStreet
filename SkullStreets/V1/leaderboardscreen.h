#ifndef LEADERBOARDSCREEN_H
#define LEADERBOARDSCREEN_H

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

class Game;


class ImageButton4 : public QPushButton {
    Q_OBJECT
public:
    explicit ImageButton4(QWidget* parent = nullptr);

    void setIcons(const QString& normalPath, const QString& hoverPath);

protected:
    void enterEvent(QEnterEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    QIcon normalIcon;
    QIcon hoverIcon;
};


class leaderboardScreen : public QWidget {
    Q_OBJECT

public:
    ImageButton4* registerButton;
    ImageButton4* menuButton;
    QLabel* leaderboardImage;

    explicit leaderboardScreen(int score, QWidget* parent = nullptr);
    ~leaderboardScreen();

    void setupButtons();
    void paintEvent(QPaintEvent *event) override;
    void applyButtonStyle(QPushButton* button, const QString& iconPath);
    QMediaPlayer* player;
    QAudioOutput* audioOutput;

public slots:
    void handleRegisterClicked();
    void handleMenuClicked();
    void updateVolume(int newVolume);

private:
    int score;

};


#endif // LEADERBOARDSCREEN_H
