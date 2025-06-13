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

ImageButton5::ImageButton5(QWidget* parent)
    : QPushButton(parent)
{}

void ImageButton5::setIcons(const QString& normalPath, const QString& hoverPath) {
    normalIcon = QIcon(normalPath);
    hoverIcon = QIcon(hoverPath);
    setIcon(normalIcon);
    setIconSize(QSize(400, 200)); // adapte selon la taille voulue
}

void ImageButton5::enterEvent(QEnterEvent* event) {
    setIcon(hoverIcon);
    QPushButton::enterEvent(event);
}

void ImageButton5::leaveEvent(QEvent* event) {
    setIcon(normalIcon);
    QPushButton::leaveEvent(event);
}


settingScreen::settingScreen(QWidget* parent)
    : QWidget(parent)
{
    QVBoxLayout* layout = new QVBoxLayout(this);


    // Création et ajout du titre (image)
    settingsImage = new QLabel(this);
    QPixmap pixmap(":/divers/screenTitle/SettingsTitle.png");
    settingsImage->setPixmap(pixmap);
    settingsImage->setAlignment(Qt::AlignCenter);
    settingsImage->adjustSize();


    menuButton = new ImageButton5(this);
    menuButton->setIcons(":/divers/screenTitle/MenuButton.png", ":/divers/screenTitle/MenuHolding.png");
    menuButton->setFixedSize(170, 90);

    QHBoxLayout* menuButtonLayout = new QHBoxLayout();
    menuButtonLayout->addStretch();
    menuButtonLayout->addWidget(menuButton);
    menuButtonLayout->addStretch();

    volumeBar = new QLabel(this);
    QPixmap volumeBarPixmap(":/divers/settings/VolumeBar.png");
    volumeBar->setPixmap(volumeBarPixmap);
    volumePoint = new QLabel(this);
    QPixmap volumePointPixmap(":/divers/settings/VolumePoint.png");
    volumePoint->setPixmap(volumePointPixmap);

    volumeBar->setFixedSize(volumeBarPixmap.size());
    volumePoint->setFixedSize(volumePointPixmap.size());


    QWidget* volumeWidget = new QWidget(this);
    volumeWidget->setFixedSize(volumeBar->pixmap().size());
    volumeWidget->setLayout(nullptr);


    volumeBar->setParent(volumeWidget);
    volumeBar->move(0, 0);
    volumeBar->show();

    volumePoint->setParent(volumeWidget);
    volumePoint->show();

    layout->addWidget(settingsImage, 0, Qt::AlignHCenter);
    layout->addWidget(volumeWidget, 0, Qt::AlignHCenter);



    // Création des boutons custom
    volumeUpButton = new ImageButton5(this);
    volumeDownButton = new ImageButton5(this);

    // Définir les icônes normal et hover
    volumeUpButton->setIcons(":/divers/settings/VolumeUpButton.png", ":/divers/settings/VolumeUpHolding.png");
    volumeDownButton->setIcons(":/divers/settings/VolumeDownButton.png", ":/divers/settings/VolumeDownHolding.png");


    // Fixer la taille des boutons
    volumeUpButton->setFixedSize(150, 150);
    volumeDownButton->setFixedSize(150, 150);

    // Crée un layout horizontal pour le contrôle du volume
    QHBoxLayout* volumeControlLayout = new QHBoxLayout();

    // Ajoute le bouton volume bas à gauche
    volumeControlLayout->addWidget(volumeDownButton);
    // Ajoute la barre de volume au centre
    volumeControlLayout->addWidget(volumeWidget);
    // Ajoute le bouton volume haut à droite
    volumeControlLayout->addWidget(volumeUpButton);

    // Centrer verticalement les boutons et la barre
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

    player = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    player->setAudioOutput(audioOutput);
    player->setSource(QUrl("qrc:/divers/sfx/menuMusic.mp3"));

    int vol = SettingsManager::instance().volume();
    currentVolume = vol; // Synchronisation du volume interne
    audioOutput->setVolume(vol / 100.0);


    player->play();

    connect(player, &QMediaPlayer::mediaStatusChanged, this, [=](QMediaPlayer::MediaStatus status) {
        if (status == QMediaPlayer::EndOfMedia) {
            player->setPosition(0);
            player->play();
        }
    });

    connect(&SettingsManager::instance(), &SettingsManager::volumeChanged,
            this, &settingScreen::updateVolume);

    connect(volumeUpButton, &QPushButton::clicked, this, &settingScreen::handleVolumeUpClicked);
    connect(menuButton, &QPushButton::clicked, this, &settingScreen::handleMenuClicked);
    connect(volumeDownButton, &QPushButton::clicked, this, &settingScreen::handleVolumeDownClicked);


    updateVolumePointPosition();

    // qDebug() << "Volume initial:" << currentVolume;
    // qDebug() << "VolumeBar size:" << volumeBar->size();
    // qDebug() << "VolumePoint size:" << volumePoint->size();


}


void settingScreen::updateVolume(int newVolume) {
    if (audioOutput)
        audioOutput->setVolume(newVolume / 100.0);
}

void settingScreen::updateVolumePointPosition() {
    if (!volumeBar || !volumePoint) return;

    int margin = 35;

    int maxX = volumeBar->width() - volumePoint->width() - 2 * margin;
    if (maxX < 0) maxX = 0;

    int x = margin + (currentVolume * maxX) / 100;
    int y = (volumeBar->height() - volumePoint->height()) / 2;

    volumePoint->move(x, y);
/*
    qDebug() << "volumeBar width:" << volumeBar->width()
             << ", volumePoint width:" << volumePoint->width()
             << ", margin:" << margin
             << ", maxX:" << maxX
             << ", x:" << x << ", y:" << y;*/
}



void settingScreen::setupButtons() {
    // Appliquer une image à chaque bouton
    applyButtonStyle(menuButton, ":/divers/screenTitle/PlayButton.png");   // Remplace avec ton chemin
    applyButtonStyle(volumeUpButton, ":/divers/screenTitle/PlayButton.png");   // Remplace avec ton chemin
    applyButtonStyle(volumeDownButton, ":/divers/screenTitle/LeaveButton.png");     // Remplace avec ton chemin

    menuButton->setFixedSize(160, 85);
    volumeUpButton->setFixedSize(160, 85);
    volumeDownButton->setFixedSize(160, 85);
}

void settingScreen::applyButtonStyle(QPushButton* button, const QString& iconPath) {
    QIcon icon(iconPath);
    button->setIcon(icon);
    button->setIconSize(QSize(400, 200));
    button->setFlat(true);

    button->setStyleSheet(R"(
        QPushButton { background-color: transparent; }
    )");
}


void settingScreen::paintEvent(QPaintEvent* event) {
    QWidget::paintEvent(event);
    QPainter painter(this);
    QPixmap background(":/divers/backgrounds/settingsBackground.png");
    painter.drawPixmap(rect(), background);
}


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


void settingScreen::handleMenuClicked() {
    if (player) {
        player->stop();
    }
    this->close();
    Menu *menu = new Menu();
    menu->show();
}


settingScreen::~settingScreen() {
    if (player) player->stop();
}
