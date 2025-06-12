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
    QLabel* settingsImage;
    QLabel* volumeTitle;
    QLabel* volumeBar;
    QLabel* volumePoint;

    explicit settingScreen(QWidget* parent = nullptr);
    ~settingScreen(); // Important pour arrêter la musique

    void setupButtons();
    void paintEvent(QPaintEvent *event) override;
    void applyButtonStyle(QPushButton* button, const QString& iconPath);
    QMediaPlayer* player;
    QAudioOutput* audioOutput;

public slots:
    void handleMenuClicked();
    void handleQuitClicked();

};

#endif // SETTINGSCREEN_H
