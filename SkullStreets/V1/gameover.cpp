//================================================================================
// Titre : gameover.cpp
// Description : Constructeur et méthode de GameOver
//================================================================================

#include "gameover.h"
#include "settingsmanager.h"
#include <QMessageBox>
#include <QApplication>
#include <QPainter>
#include <QSoundEffect>


ImageButton2::ImageButton2(QWidget* parent)
    : QPushButton(parent)
{}

void ImageButton2::setIcons(const QString& normalPath, const QString& hoverPath) {
    normalIcon = QIcon(normalPath);
    hoverIcon = QIcon(hoverPath);
    setIcon(normalIcon);
    setIconSize(QSize(400, 200)); // adapte selon la taille voulue
}

void ImageButton2::enterEvent(QEnterEvent* event) {
    setIcon(hoverIcon);
    QPushButton::enterEvent(event);
}

void ImageButton2::leaveEvent(QEvent* event) {
    setIcon(normalIcon);
    QPushButton::leaveEvent(event);
}


GameOver::GameOver(QWidget* parent)
    : QWidget(parent)
{
    QVBoxLayout* layout = new QVBoxLayout(this);


    // Création et ajout du titre (image)
    gameOverImage = new QLabel(this);
    QPixmap pixmap(":/divers/gameOverWin/GameOver.png");
    gameOverImage->setPixmap(pixmap);
    gameOverImage->setAlignment(Qt::AlignCenter);
    gameOverImage->adjustSize();

    layout->addWidget(gameOverImage, 0, Qt::AlignHCenter);

    // Création des boutons custom
    menuButton = new ImageButton2(this);
    quitButton = new ImageButton2(this);


    // Définir les icônes normal et hover
    menuButton->setIcons(":/divers/screenTitle/MenuButton.png", ":/divers/screenTitle/MenuHolding.png");
    quitButton->setIcons(":/divers/screenTitle/LeaveButton.png", ":/divers/screenTitle/LeaveHolding.png");


    // Fixer la taille des boutons
    menuButton->setFixedSize(170, 90);
    quitButton->setFixedSize(180, 90);

    // Boutons centrés horizontalement
    QHBoxLayout* menuButtonLayout = new QHBoxLayout();
    menuButtonLayout->addStretch();
    menuButtonLayout->addWidget(menuButton);
    menuButtonLayout->addStretch();

    QHBoxLayout* quitButtonLayout = new QHBoxLayout();
    quitButtonLayout->addStretch();
    quitButtonLayout->addWidget(quitButton);
    quitButtonLayout->addStretch();

    layout->addLayout(menuButtonLayout);
    layout->addLayout(quitButtonLayout);

    layout->setAlignment(Qt::AlignCenter);

    setLayout(layout);
    setStyleSheet("background: transparent;");
    showFullScreen(); // test avec show() au lieu de showFullScreen()

    player = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    player->setAudioOutput(audioOutput);
    player->setSource(QUrl("qrc:/divers/sfx/gameOverMusic.mp3"));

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
            this, &GameOver::updateVolume);

    connect(menuButton, &QPushButton::clicked, this, &GameOver::handleMenuClicked);
    connect(quitButton, &QPushButton::clicked, this, &GameOver::handleQuitClicked);


}


void GameOver::updateVolume(int newVolume) {
    if (audioOutput)
        audioOutput->setVolume(newVolume / 100.0);
}

void GameOver::setupButtons() {
    // Appliquer une image à chaque bouton
    applyButtonStyle(menuButton, ":/divers/screenTitle/PlayButton.png");   // Remplace avec ton chemin
    applyButtonStyle(quitButton, ":/divers/screenTitle/LeaveButton.png");     // Remplace avec ton chemin

    menuButton->setFixedSize(160, 85);
    quitButton->setFixedSize(185, 85);
}

void GameOver::applyButtonStyle(QPushButton* button, const QString& iconPath) {
    QIcon icon(iconPath);
    button->setIcon(icon);
    button->setIconSize(QSize(400, 200));
    button->setFlat(true);

    button->setStyleSheet(R"(
        QPushButton { background-color: transparent; }
    )");
}




void GameOver::handleMenuClicked() {
    if (player) {
        player->stop();
    }

    this->close();
    Menu *menu = new Menu();
    menu->show();
}


void GameOver::paintEvent(QPaintEvent* event) {
    QWidget::paintEvent(event);
    QPainter painter(this);
    QPixmap background(":/divers/backgrounds/LoseBackground.png");
    painter.drawPixmap(rect(), background);
}

void GameOver::handleQuitClicked() {
    QApplication::quit();
}


GameOver::~GameOver() {
    if (player) player->stop();
}
