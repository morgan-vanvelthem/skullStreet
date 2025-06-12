//================================================================================
// Titre : gameover.cpp
// Description : Constructeur et méthode de GameOver
//================================================================================

#include "leaderboardscreen.h"
#include <QMessageBox>
#include <QApplication>
#include <QPainter>
#include <QSoundEffect>


ImageButton4::ImageButton4(QWidget* parent)
    : QPushButton(parent)
{}

void ImageButton4::setIcons(const QString& normalPath, const QString& hoverPath) {
    normalIcon = QIcon(normalPath);
    hoverIcon = QIcon(hoverPath);
    setIcon(normalIcon);
    setIconSize(QSize(400, 200)); // adapte selon la taille voulue
}

void ImageButton4::enterEvent(QEnterEvent* event) {
    setIcon(hoverIcon);
    QPushButton::enterEvent(event);
}

void ImageButton4::leaveEvent(QEvent* event) {
    setIcon(normalIcon);
    QPushButton::leaveEvent(event);
}


leaderboardScreen::leaderboardScreen(QWidget* parent)
    : QWidget(parent)
{
    QVBoxLayout* layout = new QVBoxLayout(this);


    // Création et ajout du titre (image)
    leaderboardImage = new QLabel(this);
    QPixmap pixmap(":/divers/screenTitle/LeaderboardTitle.png");
    leaderboardImage->setPixmap(pixmap);
    leaderboardImage->setAlignment(Qt::AlignCenter);
    leaderboardImage->adjustSize();

    layout->addWidget(leaderboardImage, 0, Qt::AlignHCenter);

    // Création des boutons custom
    menuButton = new ImageButton4(this);
    registerButton = new ImageButton4(this);

    // Définir les icônes normal et hover
    menuButton->setIcons(":/divers/screenTitle/MenuButton.png", ":/divers/screenTitle/MenuHolding.png");
    registerButton->setIcons(":/divers/screenTitle/MenuButton.png", ":/divers/screenTitle/MenuHolding.png");

    // Fixer la taille des boutons
    menuButton->setFixedSize(170, 90);
    registerButton->setFixedSize(180, 90);

    // Boutons centrés horizontalement
    QHBoxLayout* menuButtonLayout = new QHBoxLayout();
    menuButtonLayout->addStretch();
    menuButtonLayout->addWidget(menuButton);
    menuButtonLayout->addStretch();

    QHBoxLayout* registerButtonLayout = new QHBoxLayout();
    registerButtonLayout->addStretch();
    registerButtonLayout->addWidget(registerButton);
    registerButtonLayout->addStretch();

    layout->addLayout(registerButtonLayout);
    layout->addLayout(menuButtonLayout);

    layout->setAlignment(Qt::AlignCenter);

    setLayout(layout);
    setStyleSheet("background: transparent;");
    showFullScreen(); // test avec show() au lieu de showFullScreen()

    player = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    player->setAudioOutput(audioOutput);
    player->setSource(QUrl("qrc:/divers/sfx/menuMusic.mp3"));
    audioOutput->setVolume(0.5);
    player->play();

    connect(player, &QMediaPlayer::mediaStatusChanged, this, [=](QMediaPlayer::MediaStatus status) {
        if (status == QMediaPlayer::EndOfMedia) {
            player->setPosition(0);
            player->play();
        }
    });

    connect(menuButton, &QPushButton::clicked, this, &leaderboardScreen::handleMenuClicked);
    connect(registerButton, &QPushButton::clicked, this, &leaderboardScreen::handleRegisterClicked);


}



void leaderboardScreen::setupButtons() {
    // Appliquer une image à chaque bouton
    applyButtonStyle(menuButton, ":/divers/screenTitle/PlayButton.png");   // Remplace avec ton chemin
    applyButtonStyle(registerButton, ":/divers/screenTitle/LeaveButton.png");     // Remplace avec ton chemin

    menuButton->setFixedSize(160, 85);
    registerButton->setFixedSize(185, 85);
}

void leaderboardScreen::applyButtonStyle(QPushButton* button, const QString& iconPath) {
    QIcon icon(iconPath);
    button->setIcon(icon);
    button->setIconSize(QSize(400, 200));
    button->setFlat(true);

    button->setStyleSheet(R"(
        QPushButton { background-color: transparent; }
    )");
}




void leaderboardScreen::handleMenuClicked() {
    if (player) {
        player->stop();
    }
    this->close();
    Menu *menu = new Menu();
    menu->show();
}


void leaderboardScreen::paintEvent(QPaintEvent* event) {
    QWidget::paintEvent(event);
    QPainter painter(this);
    QPixmap background(":/divers/backgrounds/leaderboardBackground.png");
    painter.drawPixmap(rect(), background);
}

void leaderboardScreen::handleRegisterClicked() {
    QApplication::quit();
}


leaderboardScreen::~leaderboardScreen() {
    if (player) player->stop();
}
