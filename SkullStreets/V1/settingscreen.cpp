//================================================================================
// Titre : settingScreen.cpp
// Description : Constructeur et méthodes de settingScreen
//================================================================================

#include "settingscreen.h"
#include "settingsmanager.h"
#include <QMessageBox>
#include <QApplication>
#include <QPainter>
#include <QSoundEffect>

/**
 * @class ImageButton5
 * @brief Bouton personnalisé affichant une icône normale et une icône au survol.
 */
ImageButton5::ImageButton5(QWidget* parent)
    : QPushButton(parent)
{}

/**
 * @brief Définit les icônes normale et au survol du bouton.
 * @param normalPath Chemin vers l'icône normale.
 * @param hoverPath Chemin vers l'icône au survol.
 */
void ImageButton5::setIcons(const QString& normalPath, const QString& hoverPath) {
    normalIcon = QIcon(normalPath);
    hoverIcon = QIcon(hoverPath);
    setIcon(normalIcon);
    setIconSize(QSize(400, 200)); ///< Taille de l'icône affichée
}

/**
 * @brief Événement déclenché lorsque le curseur entre sur le bouton.
 * Change l'icône pour celle de survol.
 * @param event Événement de type QEnterEvent
 */
void ImageButton5::enterEvent(QEnterEvent* event) {
    setIcon(hoverIcon);
    QPushButton::enterEvent(event);
}

/**
 * @brief Événement déclenché lorsque le curseur quitte le bouton.
 * Restaure l'icône normale.
 * @param event Événement Qt standard
 */
void ImageButton5::leaveEvent(QEvent* event) {
    setIcon(normalIcon);
    QPushButton::leaveEvent(event);
}

/**
 * @class settingScreen
 * @brief Widget affichant l'écran de réglages du volume et du menu.
 */
settingScreen::settingScreen(QWidget* parent)
    : QWidget(parent)
{
    // Configuration de la mise en page principale verticale
    QVBoxLayout* layout = new QVBoxLayout(this);

    // Création du titre avec une image
    settingsImage = new QLabel(this);
    QPixmap pixmap(":/divers/screenTitle/SettingsTitle.png");
    settingsImage->setPixmap(pixmap);
    settingsImage->setAlignment(Qt::AlignCenter);
    settingsImage->adjustSize();

    // Bouton menu avec icônes normal et survol
    menuButton = new ImageButton5(this);
    menuButton->setIcons(":/divers/screenTitle/MenuButton.png", ":/divers/screenTitle/MenuHolding.png");
    menuButton->setFixedSize(170, 90);

    QHBoxLayout* menuButtonLayout = new QHBoxLayout();
    menuButtonLayout->addStretch();
    menuButtonLayout->addWidget(menuButton);
    menuButtonLayout->addStretch();

    // Barre de volume et point indicateur
    volumeBar = new QLabel(this);
    QPixmap volumeBarPixmap(":/divers/settings/VolumeBar.png");
    volumeBar->setPixmap(volumeBarPixmap);

    volumePoint = new QLabel(this);
    QPixmap volumePointPixmap(":/divers/settings/VolumePoint.png");
    volumePoint->setPixmap(volumePointPixmap);

    volumeBar->setFixedSize(volumeBarPixmap.size());
    volumePoint->setFixedSize(volumePointPixmap.size());

    // Widget contenant la barre et le point pour positionner précisément
    QWidget* volumeWidget = new QWidget(this);
    volumeWidget->setFixedSize(volumeBar->pixmap().size());
    volumeWidget->setLayout(nullptr);

    volumeBar->setParent(volumeWidget);
    volumeBar->move(0, 0);
    volumeBar->show();

    volumePoint->setParent(volumeWidget);
    volumePoint->show();

    // Ajout des éléments à la mise en page principale
    layout->addWidget(settingsImage, 0, Qt::AlignHCenter);
    layout->addWidget(volumeWidget, 0, Qt::AlignHCenter);

    // Création des boutons volume + et volume -
    volumeUpButton = new ImageButton5(this);
    volumeDownButton = new ImageButton5(this);

    volumeUpButton->setIcons(":/divers/settings/VolumeUpButton.png", ":/divers/settings/VolumeUpHolding.png");
    volumeDownButton->setIcons(":/divers/settings/VolumeDownButton.png", ":/divers/settings/VolumeDownHolding.png");

    volumeUpButton->setFixedSize(150, 150);
    volumeDownButton->setFixedSize(150, 150);

    // Mise en page horizontale pour contrôle du volume
    QHBoxLayout* volumeControlLayout = new QHBoxLayout();

    volumeControlLayout->addWidget(volumeDownButton);
    volumeControlLayout->addWidget(volumeWidget);
    volumeControlLayout->addWidget(volumeUpButton);

    volumeControlLayout->setAlignment(volumeDownButton, Qt::AlignVCenter);
    volumeControlLayout->setAlignment(volumeWidget, Qt::AlignVCenter);
    volumeControlLayout->setAlignment(volumeUpButton, Qt::AlignVCenter);

    layout->addWidget(settingsImage, 0, Qt::AlignHCenter);
    layout->addLayout(volumeControlLayout);
    layout->addLayout(menuButtonLayout);

    layout->setAlignment(Qt::AlignCenter);

    setLayout(layout);
    setStyleSheet("background: transparent;");
    showFullScreen();

    // Initialisation du player audio pour musique de fond
    player = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    player->setAudioOutput(audioOutput);
    player->setSource(QUrl("qrc:/divers/sfx/menuMusic.mp3"));

    int vol = SettingsManager::instance().volume();
    currentVolume = vol;
    audioOutput->setVolume(vol / 100.0);

    player->play();

    // Boucle la musique en revenant au début à la fin
    connect(player, &QMediaPlayer::mediaStatusChanged, this, [=](QMediaPlayer::MediaStatus status) {
        if (status == QMediaPlayer::EndOfMedia) {
            player->setPosition(0);
            player->play();
        }
    });

    // Mise à jour du volume en fonction du SettingsManager
    connect(&SettingsManager::instance(), &SettingsManager::volumeChanged,
            this, &settingScreen::updateVolume);

    // Connecte les boutons volume et menu à leurs slots respectifs
    connect(volumeUpButton, &QPushButton::clicked, this, &settingScreen::handleVolumeUpClicked);
    connect(menuButton, &QPushButton::clicked, this, &settingScreen::handleMenuClicked);
    connect(volumeDownButton, &QPushButton::clicked, this, &settingScreen::handleVolumeDownClicked);

    updateVolumePointPosition();
}

/**
 * @brief Met à jour le volume de sortie audio.
 * @param newVolume Nouveau volume en pourcentage (0-100).
 */
void settingScreen::updateVolume(int newVolume) {
    if (audioOutput)
        audioOutput->setVolume(newVolume / 100.0);
}

/**
 * @brief Met à jour la position du point indicateur de volume sur la barre.
 */
void settingScreen::updateVolumePointPosition() {
    if (!volumeBar || !volumePoint) return;

    int margin = 35;
    int maxX = volumeBar->width() - volumePoint->width() - 2 * margin;
    if (maxX < 0) maxX = 0;

    int x = margin + (currentVolume * maxX) / 100;
    int y = (volumeBar->height() - volumePoint->height()) / 2;

    volumePoint->move(x, y);
}

/**
 * @brief Applique une image d'icône et un style transparent à un bouton.
 * @param button Bouton à styler.
 * @param iconPath Chemin vers l'icône à appliquer.
 */
void settingScreen::applyButtonStyle(QPushButton* button, const QString& iconPath) {
    QIcon icon(iconPath);
    button->setIcon(icon);
    button->setIconSize(QSize(400, 200));
    button->setFlat(true);

    button->setStyleSheet(R"(
        QPushButton { background-color: transparent; }
    )");
}

/**
 * @brief Événement de peinture pour dessiner le fond d'écran.
 * @param event Événement de peinture.
 */
void settingScreen::paintEvent(QPaintEvent* event) {
    QWidget::paintEvent(event);
    QPainter painter(this);
    QPixmap background(":/divers/backgrounds/settingsBackground.png");
    painter.drawPixmap(rect(), background);
}

/**
 * @brief Slot appelé lors du clic sur le bouton "volume up".
 * Augmente le volume de 10, jusqu'à 100.
 */
void settingScreen::handleVolumeUpClicked() {
    int vol = SettingsManager::instance().volume();
    if (vol < 100) {
        vol += 10;
        if (vol > 100) vol = 100;
        SettingsManager::instance().setVolume(vol);
        audioOutput->setVolume(vol / 100.0);
        currentVolume = vol;
        updateVolumePointPosition();
    }
}

/**
 * @brief Slot appelé lors du clic sur le bouton "volume down".
 * Diminue le volume de 10, jusqu'à 0.
 */
void settingScreen::handleVolumeDownClicked() {
    int vol = SettingsManager::instance().volume();
    if (vol > 0) {
        vol -= 10;
        if (vol < 0) vol = 0;
        SettingsManager::instance().setVolume(vol);
        audioOutput->setVolume(vol / 100.0);
        currentVolume = vol;
        updateVolumePointPosition();
    }
}

/**
 * @brief Slot appelé lors du clic sur le bouton menu.
 * Stoppe la musique, ferme l'écran des réglages et ouvre le menu principal.
 */
void settingScreen::handleMenuClicked() {
    if (player) {
        player->stop();
    }
    this->close();
    Menu *menu = new Menu();
    menu->show();
}

/**
 * @brief Destructeur qui stoppe la musique de fond si elle joue encore.
 */
settingScreen::~settingScreen() {
    if (player) player->stop();
}
