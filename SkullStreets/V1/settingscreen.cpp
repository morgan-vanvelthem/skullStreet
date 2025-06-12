#include "settingscreen.h"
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

    layout->addWidget(settingsImage, 0, Qt::AlignHCenter);

    // Création des boutons custom
    volumeUpButton = new ImageButton5(this);
    volumeDownButton = new ImageButton5(this);


    // Définir les icônes normal et hover
    volumeUpButton->setIcons(":/divers/screenTitle/MenuButton.png", ":/divers/screenTitle/MenuHolding.png");
    volumeDownButton->setIcons(":/divers/screenTitle/LeaveButton.png", ":/divers/screenTitle/LeaveHolding.png");


    // Fixer la taille des boutons
    volumeUpButton->setFixedSize(170, 90);
    volumeDownButton->setFixedSize(180, 90);

    // Boutons centrés horizontalement
    QHBoxLayout* volumeUpButtonLayout = new QHBoxLayout();
    volumeUpButtonLayout->addStretch();
    volumeUpButtonLayout->addWidget(volumeUpButton);
    volumeUpButtonLayout->addStretch();

    QHBoxLayout* volumeDownButtonLayout = new QHBoxLayout();
    volumeDownButtonLayout->addStretch();
    volumeDownButtonLayout->addWidget(volumeDownButton);
    volumeDownButtonLayout->addStretch();

    layout->addLayout(volumeUpButtonLayout);
    layout->addLayout(volumeDownButtonLayout);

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

    connect(volumeUpButton, &QPushButton::clicked, this, &settingScreen::handleMenuClicked);
    connect(volumeDownButton, &QPushButton::clicked, this, &settingScreen::handleQuitClicked);


}



void settingScreen::setupButtons() {
    // Appliquer une image à chaque bouton
    applyButtonStyle(volumeUpButton, ":/divers/screenTitle/PlayButton.png");   // Remplace avec ton chemin
    applyButtonStyle(volumeDownButton, ":/divers/screenTitle/LeaveButton.png");     // Remplace avec ton chemin

    volumeUpButton->setFixedSize(160, 85);
    volumeDownButton->setFixedSize(185, 85);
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




void settingScreen::handleMenuClicked() {
    if (player) {
        player->stop();
    }

    this->close();
    Menu *menu = new Menu();
    menu->show();
}


void settingScreen::paintEvent(QPaintEvent* event) {
    QWidget::paintEvent(event);
    QPainter painter(this);
    QPixmap background(":/divers/backgrounds/settingsBackground.png");
    painter.drawPixmap(rect(), background);
}

void settingScreen::handleQuitClicked() {
    QApplication::quit();
}


settingScreen::~settingScreen() {
    if (player) player->stop();
}
