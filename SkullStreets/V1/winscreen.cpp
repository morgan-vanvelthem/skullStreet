//================================================================================
/// @file win.cpp
/// @brief Constructeur et méthodes de la classe WinScreen et du bouton ImageButton3.
///
//================================================================================

#include "winscreen.h"
#include "settingsmanager.h"
#include <QMessageBox>
#include <QApplication>
#include <QPainter>
#include <QSoundEffect>

/// @brief Constructeur par défaut d'un bouton personnalisé avec images.
/// @param parent Widget parent.
ImageButton3::ImageButton3(QWidget* parent)
    : QPushButton(parent)
{}


/// @brief Définit les icônes normales et au survol du bouton.
/// @param normalPath Chemin vers l'icône normale.
/// @param hoverPath Chemin vers l'icône au survol.
void ImageButton3::setIcons(const QString& normalPath, const QString& hoverPath) {
    normalIcon = QIcon(normalPath);
    hoverIcon = QIcon(hoverPath);
    setIcon(normalIcon);
    setIconSize(QSize(400, 200)); // adapte selon la taille voulue
}

/// @brief Change l'icône quand la souris entre dans la zone du bouton.
/// @param event Événement d'entrée.
void ImageButton3::enterEvent(QEnterEvent* event) {
    setIcon(hoverIcon);
    QPushButton::enterEvent(event);
}

/// @brief Restaure l'icône normale quand la souris quitte la zone du bouton.
/// @param event Événement de sortie.
void ImageButton3::leaveEvent(QEvent* event) {
    setIcon(normalIcon);
    QPushButton::leaveEvent(event);
}

/// @brief Constructeur de la fenêtre de victoire.
/// @param finalScore Score final à afficher.
/// @param parent Widget parent.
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

    // Configuration audio
    player = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    player->setAudioOutput(audioOutput);
    player->setSource(QUrl("qrc:/divers/sfx/winMusic.mp3"));

    int vol = SettingsManager::instance().volume();
    audioOutput->setVolume(vol / 100.0);

    player->play();

    // Boucle la musique à la fin
    connect(player, &QMediaPlayer::mediaStatusChanged, this, [=](QMediaPlayer::MediaStatus status) {
        if (status == QMediaPlayer::EndOfMedia) {
            player->setPosition(0);
            player->play();
        }
    });

    // Met à jour le volume si modifié dans les paramètres
    connect(&SettingsManager::instance(), &SettingsManager::volumeChanged,
            this, &WinScreen::updateVolume);

    // Connexions des boutons
    connect(leaderboardButton, &QPushButton::clicked, this, &WinScreen::handleLeaderboardClicked);
    connect(menuButton, &QPushButton::clicked, this, &WinScreen::handleMenuClicked);
    connect(quitButton, &QPushButton::clicked, this, &WinScreen::handleQuitClicked);
}

/// @brief Met à jour le volume du son.
/// @param newVolume Nouveau volume (0-100).
void WinScreen::updateVolume(int newVolume) {
    if (audioOutput)
        audioOutput->setVolume(newVolume / 100.0);
}

/// @brief Applique le style et l'icône aux boutons.
/// @note Cette méthode n'est pas appelée dans le constructeur.
/// @see applyButtonStyle()
void WinScreen::setupButtons() {
    applyButtonStyle(menuButton, ":/divers/screenTitle/PlayButton.png");
    applyButtonStyle(quitButton, ":/divers/screenTitle/LeaveButton.png");
    applyButtonStyle(leaderboardButton, ":/divers/screenTitle/LeaderboardButton.png");

    menuButton->setFixedSize(160, 85);
    quitButton->setFixedSize(185, 85);
    leaderboardButton->setFixedSize(350, 90);
}

/// @brief Applique un style transparent et une icône à un bouton.
/// @param button Bouton à styliser.
/// @param iconPath Chemin vers l'icône.
void WinScreen::applyButtonStyle(QPushButton* button, const QString& iconPath) {
    QIcon icon(iconPath);
    button->setIcon(icon);
    button->setIconSize(this->size());
    button->setFlat(true);

    button->setStyleSheet(R"(
        QPushButton { background-color: transparent; }
    )");
}

/// @brief Slot déclenché lors du clic sur le bouton menu.
/// Ferme la fenêtre actuelle et ouvre le menu principal.
void WinScreen::handleMenuClicked() {
    if (player) {
        player->stop();
    }
    this->close();
    Menu *menu = new Menu();
    menu->show();
}

/// @brief Slot déclenché lors du clic sur le bouton leaderboard.
/// Ferme la fenêtre actuelle et ouvre l'écran des meilleurs scores.
/// @note Utilise la variable score passée au constructeur.
void WinScreen::handleLeaderboardClicked() {
    if (player) {
        player->stop();
    }
    this->close();
    leaderboardScreen *leaderboardscreen = new leaderboardScreen(score);
    leaderboardscreen->show();
}

/// @brief Événement de peinture personnalisé pour afficher le fond.
void WinScreen::paintEvent(QPaintEvent* event) {
    QWidget::paintEvent(event);
    QPainter painter(this);
    QPixmap background(":/divers/backgrounds/WinBackground.png");
    painter.drawPixmap(this->rect(), background.scaled(this->size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation));
}

/// @brief Slot déclenché lors du clic sur le bouton quitter.
/// Quitte l'application.
void WinScreen::handleQuitClicked() {
    QApplication::quit();
}

/// @brief Destructeur.
/// Arrête la lecture audio si active.
WinScreen::~WinScreen() {
    if (player) player->stop();
}
