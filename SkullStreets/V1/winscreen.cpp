//================================================================================
// Titre : win.cpp
// Description : Constructeur et méthodes de Win
//================================================================================

#include "winscreen.h"
#include "settingsmanager.h"
#include <QMessageBox>
#include <QApplication>
#include <QPainter>
#include <QSoundEffect>


ImageButton3::ImageButton3(QWidget* parent)
    : QPushButton(parent)
{}

void ImageButton3::setIcons(const QString& normalPath, const QString& hoverPath) {
    normalIcon = QIcon(normalPath);
    hoverIcon = QIcon(hoverPath);
    setIcon(normalIcon);
    setIconSize(QSize(400, 200)); // adapte selon la taille voulue
}

void ImageButton3::enterEvent(QEnterEvent* event) {
    setIcon(hoverIcon);
    QPushButton::enterEvent(event);
}

void ImageButton3::leaveEvent(QEvent* event) {
    setIcon(normalIcon);
    QPushButton::leaveEvent(event);
}

WinScreen::WinScreen(int finalScore, QWidget* parent)
    : QWidget(parent), score(finalScore)
{
    QVBoxLayout* layout = new QVBoxLayout(this);

    winnerImage = new QLabel(this);
    QPixmap pixmap(":/divers/gameOverWin/YouWin.png");
    winnerImage->setPixmap(pixmap);
    winnerImage->setAlignment(Qt::AlignCenter);
    winnerImage->adjustSize();

    layout->addWidget(winnerImage, 0, Qt::AlignHCenter);

    // Création des boutons custom
    leaderboardButton = new ImageButton3(this);
    menuButton = new ImageButton3(this);
    quitButton = new ImageButton3(this);


    // Définir les icônes normal et hover
    leaderboardButton->setIcons(":/divers/screenTitle/LeaderboardButton.png", ":/divers/screenTitle/LeaderboardHolding.png");
    menuButton->setIcons(":/divers/screenTitle/MenuButton.png", ":/divers/screenTitle/MenuHolding.png");
    quitButton->setIcons(":/divers/screenTitle/LeaveButton.png", ":/divers/screenTitle/LeaveHolding.png");


    // Fixer la taille des boutons
    leaderboardButton->setFixedSize(350, 90);
    menuButton->setFixedSize(170, 90);
    quitButton->setFixedSize(180, 90);

    // Boutons centrés horizontalement
    QHBoxLayout* leaderboardButtonLayout = new QHBoxLayout();
    leaderboardButtonLayout->addStretch();
    leaderboardButtonLayout->addWidget(leaderboardButton);
    leaderboardButtonLayout->addStretch();

    QHBoxLayout* menuButtonLayout = new QHBoxLayout();
    menuButtonLayout->addStretch();
    menuButtonLayout->addWidget(menuButton);
    menuButtonLayout->addStretch();

    QHBoxLayout* quitButtonLayout = new QHBoxLayout();
    quitButtonLayout->addStretch();
    quitButtonLayout->addWidget(quitButton);
    quitButtonLayout->addStretch();

    layout->addLayout(leaderboardButtonLayout);
    layout->addLayout(menuButtonLayout);
    layout->addLayout(quitButtonLayout);

    layout->setAlignment(Qt::AlignCenter);

    setLayout(layout);
    setStyleSheet("background: transparent;");
    showFullScreen(); // test avec show() au lieu de showFullScreen()

    player = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    player->setAudioOutput(audioOutput);
    player->setSource(QUrl("qrc:/divers/sfx/winMusic.mp3"));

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
            this, &WinScreen::updateVolume);

    connect(leaderboardButton, &QPushButton::clicked, this, &WinScreen::handleLeaderboardClicked);
    connect(menuButton, &QPushButton::clicked, this, &WinScreen::handleMenuClicked);
    connect(quitButton, &QPushButton::clicked, this, &WinScreen::handleQuitClicked);


}

void WinScreen::updateVolume(int newVolume) {
    if (audioOutput)
        audioOutput->setVolume(newVolume / 100.0);
}


void WinScreen::setupButtons() {
    // Appliquer une image à chaque bouton
    applyButtonStyle(menuButton, ":/divers/screenTitle/PlayButton.png");   // Remplace avec ton chemin
    applyButtonStyle(quitButton, ":/divers/screenTitle/LeaveButton.png");     // Remplace avec ton chemin
    applyButtonStyle(leaderboardButton, ":/divers/screenTitle/LeaderboardButton.png");     // Remplace avec ton chemin

    menuButton->setFixedSize(160, 85);
    quitButton->setFixedSize(185, 85);
    leaderboardButton->setFixedSize(350, 90);

}

void WinScreen::applyButtonStyle(QPushButton* button, const QString& iconPath) {
    QIcon icon(iconPath);
    button->setIcon(icon);
    button->setIconSize(this->size());
    button->setFlat(true);

    button->setStyleSheet(R"(
        QPushButton { background-color: transparent; }
    )");
}


void WinScreen::handleMenuClicked() {
    if (player) {
        player->stop();
    }
    this->close();
    Menu *menu = new Menu();
    menu->show();
}

void WinScreen::handleLeaderboardClicked() {
    if (player) {
        player->stop();
    }
    this->close();
    leaderboardScreen *leaderboardscreen = new leaderboardScreen(score);
    leaderboardscreen->show();
}


void WinScreen::paintEvent(QPaintEvent* event) {
    QWidget::paintEvent(event);
    QPainter painter(this);
    QPixmap background(":/divers/backgrounds/WinBackground.png");
    painter.drawPixmap(this->rect(), background.scaled(this->size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation));

}


void WinScreen::handleQuitClicked() {
    QApplication::quit();
}


WinScreen::~WinScreen() {
    if (player) player->stop();
}
