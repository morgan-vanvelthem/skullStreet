//================================================================================
// Titre : creditscreen.cpp
// Description : Constructeur et méthode de creditScreen
//================================================================================

#include "creditscreen.h"
#include "settingsmanager.h"
#include <QMessageBox>
#include <QApplication>
#include <QPainter>
#include <QSoundEffect>

ImageButton6::ImageButton6(QWidget* parent)
    : QPushButton(parent)
{}

void ImageButton6::setIcons(const QString& normalPath, const QString& hoverPath)
{
    normalIcon = QIcon(normalPath);
    hoverIcon = QIcon(hoverPath);
    setIcon(normalIcon);
    setIconSize(QSize(400, 200)); // adapte selon la taille voulue
}

void ImageButton6::enterEvent(QEnterEvent* event)
{
    setIcon(hoverIcon);
    QPushButton::enterEvent(event);
}

void ImageButton6::leaveEvent(QEvent* event)
{
    setIcon(normalIcon);
    QPushButton::leaveEvent(event);
}


creditScreen::creditScreen(QWidget* parent)
    : QWidget(parent)
{
    QVBoxLayout* layout = new QVBoxLayout(this);


    // Création et ajout du titre (image)
    creditsImage = new QLabel(this);
    QPixmap pixmap(":/divers/screenTitle/CreditsTitle.png");
    creditsImage->setPixmap(pixmap);
    creditsImage->setAlignment(Qt::AlignCenter);
    creditsImage->adjustSize();

    name1 = new QLabel(this);
    QPixmap pixmapName1(":/divers/names/CaillaudEvans.png");
    QPixmap scaledName1 = pixmapName1.scaledToWidth(425, Qt::SmoothTransformation);
    name1->setPixmap(scaledName1);
    name1->setAlignment(Qt::AlignCenter);
    name1->adjustSize();


    name2 = new QLabel(this);
    QPixmap pixmapName2 (":/divers/names/NaitBrahimBayane.png");
    QPixmap scaledName2 = pixmapName2.scaledToWidth(425, Qt::SmoothTransformation);
    name2->setPixmap(scaledName2);
    name2->setAlignment(Qt::AlignCenter);
    name2->adjustSize();

    name3 = new QLabel(this);
    QPixmap pixmapName3 (":/divers/names/VanvelthemMorgan.png");
    QPixmap scaledName3 = pixmapName3.scaledToWidth(425, Qt::SmoothTransformation);
    name3->setPixmap(scaledName3);
    name3->setAlignment(Qt::AlignCenter);
    name3->adjustSize();

    name4 = new QLabel(this);
    QPixmap pixmapName4 (":/divers/names/ZidaneSalim.png");
    QPixmap scaledName4 = pixmapName4.scaledToWidth(425, Qt::SmoothTransformation);
    name4->setPixmap(scaledName4);
    name4->setAlignment(Qt::AlignCenter);
    name4->adjustSize();

    layout->addWidget(creditsImage, 0, Qt::AlignHCenter);
    layout->addWidget(name1, 0, Qt::AlignHCenter);
    layout->addWidget(name2, 0, Qt::AlignHCenter);
    layout->addWidget(name3, 0, Qt::AlignHCenter);
    layout->addWidget(name4, 0, Qt::AlignHCenter);


    // Création des boutons custom
    menuButton = new ImageButton6(this);

    // Définir les icônes normal et hover
    menuButton->setIcons(":/divers/screenTitle/MenuButton.png", ":/divers/screenTitle/MenuHolding.png");

    // Fixer la taille des boutons
    menuButton->setFixedSize(170, 90);

    // Boutons centrés horizontalement
    QHBoxLayout* menuButtonLayout = new QHBoxLayout();
    menuButtonLayout->addStretch();
    menuButtonLayout->addWidget(menuButton);
    menuButtonLayout->addStretch();

    layout->addLayout(menuButtonLayout);

    layout->setAlignment(Qt::AlignCenter);

    setLayout(layout);
    setStyleSheet("background: transparent;");
    showFullScreen(); // test avec show() au lieu de showFullScreen()

    player = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    player->setAudioOutput(audioOutput);
    player->setSource(QUrl("qrc:/divers/sfx/menuMusic.mp3"));

    // Volume initial
    int vol = SettingsManager::instance().volume();
    audioOutput->setVolume(vol / 100.0);

    player->play();

    connect(player, &QMediaPlayer::mediaStatusChanged, this, [=](QMediaPlayer::MediaStatus status)
            {
        if (status == QMediaPlayer::EndOfMedia)
        {
            player->setPosition(0);
            player->play();
        }
    });

    connect(&SettingsManager::instance(), &SettingsManager::volumeChanged,
            this, &creditScreen::updateVolume);

    connect(menuButton, &QPushButton::clicked, this, &creditScreen::handleMenuClicked);
}

void creditScreen::updateVolume(int newVolume)
{
    if (audioOutput) {
        audioOutput->setVolume(newVolume / 100.0);
    }
}

void creditScreen::setupButtons()
{
    // Appliquer une image à chaque bouton
    applyButtonStyle(menuButton, ":/divers/screenTitle/PlayButton.png");   // Remplace avec ton chemin

    menuButton->setFixedSize(160, 85);
}

void creditScreen::applyButtonStyle(QPushButton* button, const QString& iconPath)
{
    QIcon icon(iconPath);
    button->setIcon(icon);
    button->setIconSize(QSize(400, 200));
    button->setFlat(true);

    button->setStyleSheet(R"(
        QPushButton { background-color: transparent; }
    )");
}


void creditScreen::handleMenuClicked()
{
    if (player)
    {
        player->stop();
    }
    this->close();
    Menu *menu = new Menu();
    menu->show();
}


void creditScreen::paintEvent(QPaintEvent* event)
{
    QWidget::paintEvent(event);
    QPainter painter(this);
    QPixmap background(":/divers/backgrounds/background.png");
    painter.drawPixmap(rect(), background);
}

creditScreen::~creditScreen()
{
    if (player) player->stop();
}
