//================================================================================
// Titre : menu.cpp
// Description : Constructeur et méthode de Menu
//================================================================================

#include "menu.h"
#include "settingsmanager.h"
#include <QMessageBox>
#include <QApplication>
#include <QPainter>
#include <QSoundEffect>
#include "settingscreen.h"
#include "creditscreen.h"


ImageButton::ImageButton(QWidget* parent)
    : QPushButton(parent)
{}

void ImageButton::setIcons(const QString& normalPath, const QString& hoverPath) {
    normalIcon = QIcon(normalPath);
    hoverIcon = QIcon(hoverPath);
    setIcon(normalIcon);
    setIconSize(QSize(400, 200)); // adapte selon la taille voulue
}

void ImageButton::enterEvent(QEnterEvent* event) {
    setIcon(hoverIcon);
    QPushButton::enterEvent(event);
}

void ImageButton::leaveEvent(QEvent* event) {
    setIcon(normalIcon);
    QPushButton::leaveEvent(event);
}


/*


Menu::Menu(QWidget* parent)
    : QWidget(parent)
{
    startButton = new QPushButton("Jouer", this);
    quitButton = new QPushButton("Quitter", this);
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->addWidget(startButton);
    layout->addWidget(quitButton);

    setLayout(layout);

    connect(startButton, &QPushButton::clicked, this, &Menu::handleStartClicked);
    connect(quitButton, &QPushButton::clicked, this, &Menu::handleQuitClicked);
}



void Menu::handleStartClicked() {
    // Exemple d'action : afficher un message
    this->close();
    Game *game = new Game();    // Création de l’instance
    GUI *gui = new GUI(game);   // On passe l’instance à GUI
    gui->show();
    // Ici tu peux lancer ta logique de démarrage de jeu/app
}

void Menu::handleQuitClicked() {
    QApplication::quit();
}


*/


// template préparé menu avec image par boutton

Menu::Menu(QWidget* parent)
    : QWidget(parent)
{
    QVBoxLayout* layout = new QVBoxLayout(this);


    // Création et ajout du titre (image)
    titleImage = new QLabel(this);
    QPixmap pixmap(":/divers/screenTitle/SkullStreetsTitle.png");
    titleImage->setPixmap(pixmap);
    titleImage->setAlignment(Qt::AlignCenter);
    titleImage->adjustSize();

    layout->addWidget(titleImage, 0, Qt::AlignHCenter);

    // Création des boutons custom
    startButton = new ImageButton(this);
    quitButton = new ImageButton(this);
    creditsButton = new ImageButton(this);
    settingsButton = new ImageButton(this);



    // Définir les icônes normal et hover
    startButton->setIcons(":/divers/screenTitle/PlayButton.png", ":/divers/screenTitle/PlayHolding.png");
    quitButton->setIcons(":/divers/screenTitle/LeaveButton.png", ":/divers/screenTitle/LeaveHolding.png");
    creditsButton->setIcons(":/divers/screenTitle/CreditsButton.png", ":/divers/screenTitle/CreditsHolding.png");
    settingsButton->setIcons(":/divers/screenTitle/SettingsButton.png", ":/divers/screenTitle/SettingsHolding.png");


    // Fixer la taille des boutons
    startButton->setFixedSize(170, 90);
    quitButton->setFixedSize(180, 90);
    creditsButton->setFixedSize(240, 90);
    settingsButton->setFixedSize(350, 90);

    // Boutons centrés horizontalement
    QHBoxLayout* startButtonLayout = new QHBoxLayout();
    startButtonLayout->addStretch();
    startButtonLayout->addWidget(startButton);
    startButtonLayout->addStretch();

    QHBoxLayout* quitButtonLayout = new QHBoxLayout();
    quitButtonLayout->addStretch();
    quitButtonLayout->addWidget(quitButton);
    quitButtonLayout->addStretch();

    QHBoxLayout* creditsButtonLayout = new QHBoxLayout();
    creditsButtonLayout->addStretch();
    creditsButtonLayout->addWidget(creditsButton);
    creditsButtonLayout->addStretch();

    QHBoxLayout* settingsButtonLayout = new QHBoxLayout();
    settingsButtonLayout->addStretch();
    settingsButtonLayout->addWidget(settingsButton);
    settingsButtonLayout->addStretch();

    layout->addLayout(startButtonLayout);
    layout->addLayout(settingsButtonLayout);
    layout->addLayout(creditsButtonLayout);
    layout->addLayout(quitButtonLayout);

    layout->setAlignment(Qt::AlignCenter);

    setLayout(layout);
    showFullScreen();
    this->setStyleSheet("background: transparent;");

    player = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    player->setAudioOutput(audioOutput);
    player->setSource(QUrl("qrc:/divers/sfx/menuMusic.mp3"));

    int vol = SettingsManager::instance().volume();
    audioOutput->setVolume(vol / 100.0);

    player->play();

    connect(player, &QMediaPlayer::mediaStatusChanged, this, [=](QMediaPlayer::MediaStatus status) {
        if (status == QMediaPlayer::EndOfMedia) {
            player->setPosition(0);
            player->play();
        }
    });

    connect(&SettingsManager::instance(), &SettingsManager::volumeChanged,
            this, &Menu::updateVolume);

    connect(startButton, &QPushButton::clicked, this, &Menu::handleStartClicked);
    connect(quitButton, &QPushButton::clicked, this, &Menu::handleQuitClicked);
    connect(settingsButton, &QPushButton::clicked, this, &Menu::handleSettingsClicked);
    connect(creditsButton, &QPushButton::clicked, this, &Menu::handleCreditClicked);


}

void Menu::updateVolume(int newVolume) {
    if (audioOutput) {
        audioOutput->setVolume(newVolume / 100.0);
    }
}


void Menu::setupButtons() {
    // Appliquer une image à chaque bouton
    applyButtonStyle(startButton, ":/divers/screenTitle/PlayButton.png");   // Remplace avec ton chemin
    applyButtonStyle(quitButton, ":/divers/screenTitle/LeaveButton.png");     // Remplace avec ton chemin

    startButton->setFixedSize(160, 85);
    quitButton->setFixedSize(185, 85);
}

void Menu::applyButtonStyle(QPushButton* button, const QString& iconPath) {
    QIcon icon(iconPath);
    button->setIcon(icon);
    button->setIconSize(QSize(400, 200));
    button->setFlat(true);

    button->setStyleSheet(R"(
        QPushButton { background-color: transparent; }
    )");
}




void Menu::handleStartClicked() {
    if (player) {
        player->stop();
    }

    this->close();
    Game *game = new Game(this);
    GUI *gui = new GUI(game);
    game->setGUI(gui);
    gui->show();

}

void Menu::handleSettingsClicked() {
    if (player) {
        player->stop();
    }

    this->close();
    settingScreen *settings = new settingScreen();
    settings->show();

}

void Menu::handleCreditClicked(){
    if (player) {
        player->stop();
    }

    this->close();
    creditScreen *credits = new creditScreen();
    credits->show();
};


void Menu::paintEvent(QPaintEvent* event) {
    QPainter painter(this);
    QPixmap background(":/divers/backgrounds/background.png");
    painter.drawPixmap(rect(), background);
    QWidget::paintEvent(event);
}


void Menu::handleQuitClicked() {
    QApplication::quit();
}


Menu::~Menu() {
    if (player) player->stop();
}
