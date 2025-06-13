//================================================================================
/// \file menu.cpp
/// \brief Implémentation de la classe Menu et de la classe ImageButton.
///
/// Ce fichier contient le constructeur, les méthodes de gestion des boutons,
/// ainsi que la gestion des événements pour le menu principal du jeu.
/// Le menu affiche un titre, plusieurs boutons personnalisés avec icônes,
/// joue une musique de fond, et gère la navigation vers différentes fenêtres.
///
//================================================================================

#include "menu.h"
#include "settingsmanager.h"
#include <QMessageBox>
#include <QApplication>
#include <QPainter>
#include <QSoundEffect>
#include "settingscreen.h"
#include "creditscreen.h"

/// \class ImageButton
/// \brief Bouton personnalisé avec icônes normales et au survol.
///
/// Cette classe dérive de QPushButton et permet de changer l'icône
/// lorsque le pointeur de la souris entre ou quitte le bouton.
ImageButton::ImageButton(QWidget* parent)
    : QPushButton(parent)
{}

/// \brief Définit les icônes pour l'état normal et l'état au survol.
/// \param normalPath Chemin vers l'icône normale.
/// \param hoverPath Chemin vers l'icône affichée au survol.
void ImageButton::setIcons(const QString& normalPath, const QString& hoverPath) {
    normalIcon = QIcon(normalPath);
    hoverIcon = QIcon(hoverPath);
    setIcon(normalIcon);
    setIconSize(QSize(400, 200)); ///< Taille de l'icône
}

/// \brief Gère l'événement lorsque la souris entre dans le bouton.
/// \param event Événement d'entrée de la souris.
void ImageButton::enterEvent(QEnterEvent* event) {
    setIcon(hoverIcon);
    QPushButton::enterEvent(event);
}

/// \brief Gère l'événement lorsque la souris quitte le bouton.
/// \param event Événement de sortie de la souris.
void ImageButton::leaveEvent(QEvent* event) {
    setIcon(normalIcon);
    QPushButton::leaveEvent(event);
}

/// \class Menu
/// \brief Classe principale du menu du jeu.
///
/// Affiche le menu avec le titre, les boutons de navigation (démarrer, quitter,
/// crédits, paramètres), joue la musique de fond et gère les interactions.
Menu::Menu(QWidget* parent)
    : QWidget(parent)
{
    QVBoxLayout* layout = new QVBoxLayout(this);

    /// Création et affichage du titre avec une image
    titleImage = new QLabel(this);
    QPixmap pixmap(":/divers/screenTitle/SkullStreetsTitle.png");
    titleImage->setPixmap(pixmap);
    titleImage->setAlignment(Qt::AlignCenter);
    titleImage->adjustSize();

    layout->addWidget(titleImage, 0, Qt::AlignHCenter);

    // Création des boutons personnalisés
    startButton = new ImageButton(this);
    quitButton = new ImageButton(this);
    creditsButton = new ImageButton(this);
    settingsButton = new ImageButton(this);

    // Définition des icônes normales et au survol
    startButton->setIcons(":/divers/screenTitle/PlayButton.png", ":/divers/screenTitle/PlayHolding.png");
    quitButton->setIcons(":/divers/screenTitle/LeaveButton.png", ":/divers/screenTitle/LeaveHolding.png");
    creditsButton->setIcons(":/divers/screenTitle/CreditsButton.png", ":/divers/screenTitle/CreditsHolding.png");
    settingsButton->setIcons(":/divers/screenTitle/SettingsButton.png", ":/divers/screenTitle/SettingsHolding.png");

    // Fixation des tailles des boutons
    startButton->setFixedSize(170, 90);
    quitButton->setFixedSize(180, 90);
    creditsButton->setFixedSize(240, 90);
    settingsButton->setFixedSize(350, 90);

    // Boutons centrés horizontalement avec layouts horizontaux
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

    // Ajout des layouts boutons dans le layout principal
    layout->addLayout(startButtonLayout);
    layout->addLayout(settingsButtonLayout);
    layout->addLayout(creditsButtonLayout);
    layout->addLayout(quitButtonLayout);

    layout->setAlignment(Qt::AlignCenter);

    setLayout(layout);
    showFullScreen();
    this->setStyleSheet("background: transparent;");

    // Configuration du player audio pour la musique du menu
    player = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    player->setAudioOutput(audioOutput);
    player->setSource(QUrl("qrc:/divers/sfx/menuMusic.mp3"));

    int vol = SettingsManager::instance().volume();
    audioOutput->setVolume(vol / 100.0);

    player->play();

    // Connexion au signal de changement de volume
    connect(&SettingsManager::instance(), &SettingsManager::volumeChanged,
            this, &Menu::updateVolume);

    // Connexion des signaux des boutons aux slots correspondants
    connect(startButton, &QPushButton::clicked, this, &Menu::handleStartClicked);
    connect(quitButton, &QPushButton::clicked, this, &Menu::handleQuitClicked);
    connect(settingsButton, &QPushButton::clicked, this, &Menu::handleSettingsClicked);
    connect(creditsButton, &QPushButton::clicked, this, &Menu::handleCreditClicked);
}

/// \brief Met à jour le volume de la musique.
/// \param newVolume Nouveau volume (0-100).
void Menu::updateVolume(int newVolume) {
    if (audioOutput) {
        audioOutput->setVolume(newVolume / 100.0);
    }
}

/// \brief Applique un style personnalisé aux boutons (icône et fond transparent).
/// \param button Pointeur vers le QPushButton.
/// \param iconPath Chemin vers l'icône à appliquer.
void Menu::applyButtonStyle(QPushButton* button, const QString& iconPath) {
    QIcon icon(iconPath);
    button->setIcon(icon);
    button->setIconSize(QSize(400, 200));
    button->setFlat(true);

    button->setStyleSheet(R"(
        QPushButton { background-color: transparent; }
    )");
}




/// \brief Slot appelé lors du clic sur le bouton "Start".
///
/// Arrête la musique, ferme le menu, crée une instance du jeu et de l'interface graphique,
/// puis affiche l'interface du jeu.
void Menu::handleStartClicked()
{
    if (player) {
        player->stop();
    }

    this->close();
    Game *game = new Game(this);
    GUI *gui = new GUI(game);
    game->setGUI(gui);
    gui->show();
}

/// \brief Slot appelé lors du clic sur le bouton "Settings".
///
/// Arrête la musique, ferme le menu et affiche l'écran des paramètres.
void Menu::handleSettingsClicked() {
    if (player) {
        player->stop();
    }

    this->close();
    settingScreen *settings = new settingScreen();
    settings->show();
}

/// \brief Slot appelé lors du clic sur le bouton "Credits".
///
/// Arrête la musique, ferme le menu et affiche l'écran des crédits.
void Menu::handleCreditClicked(){
    if (player) {
        player->stop();
    }

    this->close();
    creditScreen *credits = new creditScreen();
    credits->show();
}

/// \brief Dessine le fond du menu.
///
/// \param event Événement de peinture.
void Menu::paintEvent(QPaintEvent* event) {
    QPainter painter(this);
    QPixmap background(":/divers/backgrounds/background.png");
    painter.drawPixmap(rect(), background);
    QWidget::paintEvent(event);
}

/// \brief Slot appelé lors du clic sur le bouton "Quit".
///
/// Quitte l'application.
void Menu::handleQuitClicked() {
    QApplication::quit();
}

/// \brief Destructeur.
///
/// Arrête la musique si nécessaire.
Menu::~Menu() {
    if (player) player->stop();
}
