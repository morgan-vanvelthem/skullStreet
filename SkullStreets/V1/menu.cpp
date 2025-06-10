//================================================================================
// Titre : menu.cpp
// Description : Constructeur et méthode de Menu
//================================================================================

#include "menu.h"
#include <QMessageBox>
#include <QApplication>
#include <QPainter>
#include <QSoundEffect>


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

    // Définir les icônes normal et hover
    startButton->setIcons(":/divers/screenTitle/PlayButton.png", ":/divers/screenTitle/PlayHolding.png");
    quitButton->setIcons(":/divers/screenTitle/LeaveButton.png", ":/divers/screenTitle/LeaveHolding.png");

    // Fixer la taille des boutons
    startButton->setFixedSize(170, 90);
    quitButton->setFixedSize(180, 90);

    // Boutons centrés horizontalement
    QHBoxLayout* startButtonLayout = new QHBoxLayout();
    startButtonLayout->addStretch();
    startButtonLayout->addWidget(startButton);
    startButtonLayout->addStretch();

    QHBoxLayout* quitButtonLayout = new QHBoxLayout();
    quitButtonLayout->addStretch();
    quitButtonLayout->addWidget(quitButton);
    quitButtonLayout->addStretch();

    layout->addLayout(startButtonLayout);
    layout->addLayout(quitButtonLayout);

    layout->setAlignment(Qt::AlignCenter);

    setLayout(layout);
    showFullScreen();
    this->setStyleSheet("background: transparent;");

    // // 🎵 Musique de fond
    // sound = new QSoundEffect(this);
    // sound->setSource(QUrl("qrc:/divers/sfx/menuMusic.wav"));
    // sound->setLoopCount(QSoundEffect::Infinite);
    // sound->setVolume(0.5);
    // sound->play();


    // player = new QMediaPlayer(this);
    // audioOutput = new QAudioOutput(this);
    // player->setAudioOutput(audioOutput);
    // player->setSource(QUrl("qrc:/divers/sfx/menuMusic.wav"));
    // audioOutput->setVolume(0.5);  // volume 0 à 1
    // player->play();

    // Boucle manuelle
    // connect(player, &QMediaPlayer::mediaStatusChanged, this, [=](QMediaPlayer::MediaStatus status) {
    //     if (status == QMediaPlayer::EndOfMedia) {
    //         player->setPosition(0);
    //         player->play();
    //     }
    // });s

    connect(startButton, &QPushButton::clicked, this, &Menu::handleStartClicked);
    connect(quitButton, &QPushButton::clicked, this, &Menu::handleQuitClicked);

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
    // if (player) {
    //     player->stop();
    //     sound->stop();        // ⛔ Arrêter la musique
    // }

    this->close();
    Game *game = new Game();    // Création de l’instance
    GUI *gui = new GUI(game);   // On passe l’instance à GUI
    gui->show();
}


void Menu::paintEvent(QPaintEvent* event) {
    QPainter painter(this);
    QPixmap background(":/divers/screenTitle/background.png");
    painter.drawPixmap(rect(), background);
    QWidget::paintEvent(event);
}


void Menu::handleQuitClicked() {
    QApplication::quit();
}


Menu::~Menu() {
    if (player) player->stop();
}
