#ifndef SETTINGSCREEN_H
#define SETTINGSCREEN_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMediaPlayer>
#include <QAudioOutput>

#include <menu.h>


class ImageButton5 : public QPushButton {
    Q_OBJECT
public:
    explicit ImageButton5(QWidget* parent = nullptr);

    void setIcons(const QString& normalPath, const QString& hoverPath);

protected:
    void enterEvent(QEnterEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    QIcon normalIcon;
    QIcon hoverIcon;
};

class settingScreen: public QWidget {
    Q_OBJECT
public:
    ImageButton5* volumeUpButton;
    ImageButton5* volumeDownButton;
    ImageButton5* menuButton;
    QLabel* settingsImage;

    explicit settingScreen(QWidget* parent = nullptr);
    ~settingScreen(); // Important pour arrêter la musique

    void setupButtons();
    void paintEvent(QPaintEvent *event) override;
    void applyButtonStyle(QPushButton* button, const QString& iconPath);

private:
    int currentVolume = 50;
    QLabel* volumeBar;
    QLabel* volumePoint;
    QMediaPlayer* player;
    QAudioOutput* audioOutput;
    void updateVolumePointPosition();



public slots:
    void handleVolumeUpClicked();
    void handleVolumeDownClicked();
    void updateVolume(int newVolume);
    void handleMenuClicked();

};

#endif // SETTINGSCREEN_H
