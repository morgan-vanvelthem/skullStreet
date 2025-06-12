//================================================================================
// Titre : menu.h
// Description : Détails de la classe Menu
//================================================================================

#ifndef MENU_H
#define MENU_H

#include "qsoundeffect.h"
#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMediaPlayer>
#include <QAudioOutput>

#include "settingsmanager.h"
#include <game.h>
#include <gui.h>
#include <map.h>

// ----------- ImageButton : QPushButton personnalisé avec changement d'icône au hover --------------
class ImageButton : public QPushButton {
    Q_OBJECT
public:
    explicit ImageButton(QWidget* parent = nullptr);

    void setIcons(const QString& normalPath, const QString& hoverPath);

protected:
    void enterEvent(QEnterEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    QIcon normalIcon;
    QIcon hoverIcon;
};

// ----------------------------------------- Menu ---------------------------------------------------

class Menu : public QWidget {
    Q_OBJECT

public:
    explicit Menu(QWidget* parent = nullptr);
    ~Menu(); // Important pour arrêter la musique

    ImageButton* startButton;
    ImageButton* quitButton;
    ImageButton* creditsButton;
    ImageButton* settingsButton;
    QLabel* titleImage;

    void setupButtons();
    void paintEvent(QPaintEvent *event) override;
    void applyButtonStyle(QPushButton* button, const QString& iconPath);
    QMediaPlayer* player;
    QAudioOutput* audioOutput;

public slots:
    void handleStartClicked();
    void handleCreditClicked();
    void handleSettingsClicked();
    void updateVolume(int newVolume);
    void handleQuitClicked();

};

#endif // MENU_H
