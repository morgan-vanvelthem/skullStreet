//================================================================================
// Titre       : gameover.cpp
// Description : Implémentation de la classe GameOver et du bouton personnalisé ImageButton2
//================================================================================

#include "gameover.h"
#include "settingsmanager.h"
#include <QMessageBox>
#include <QApplication>
#include <QPainter>
#include <QSoundEffect>

/**
 * @class ImageButton2
 * @brief Bouton personnalisé avec icônes pour état normal et survol.
 */
ImageButton2::ImageButton2(QWidget* parent)
    : QPushButton(parent)
{}

/**
 * @brief Définit les icônes normale et hover pour le bouton.
 * @param normalPath Chemin vers l'icône normale.
 * @param hoverPath Chemin vers l'icône au survol.
 */
void ImageButton2::setIcons(const QString& normalPath, const QString& hoverPath)
{
    normalIcon = QIcon(normalPath);
    hoverIcon = QIcon(hoverPath);
    setIcon(normalIcon);
    setIconSize(QSize(400, 200)); /**< Taille fixe des icônes */
}

/**
 * @brief Gestionnaire d'événement appelé lorsque la souris entre dans le bouton.
 * Change l'icône pour l'icône de survol.
 * @param event Événement d'entrée de la souris.
 */
void ImageButton2::enterEvent(QEnterEvent* event)
{
    setIcon(hoverIcon);
    QPushButton::enterEvent(event);
}

/**
 * @brief Gestionnaire d'événement appelé lorsque la souris quitte le bouton.
 * Restaure l'icône normale.
 * @param event Événement de sortie de la souris.
 */
void ImageButton2::leaveEvent(QEvent* event)
{
    setIcon(normalIcon);
    QPushButton::leaveEvent(event);
}

/**
 * @class GameOver
 * @brief Fenêtre affichée lors de la fin de partie avec boutons Menu et Quitter.
 */
GameOver::GameOver(QWidget* parent)
    : QWidget(parent)
{
    // Création du layout principal vertical
    QVBoxLayout* layout = new QVBoxLayout(this);

    // Ajout du titre "Game Over" sous forme d'image centrée
    gameOverImage = new QLabel(this);
    QPixmap pixmap(":/divers/gameOverWin/GameOver.png");
    gameOverImage->setPixmap(pixmap);
    gameOverImage->setAlignment(Qt::AlignCenter);
    gameOverImage->adjustSize();
    layout->addWidget(gameOverImage, 0, Qt::AlignHCenter);

    // Création des boutons personnalisés
    menuButton = new ImageButton2(this);
    quitButton = new ImageButton2(this);

    // Configuration des icônes normales et au survol
    menuButton->setIcons(":/divers/screenTitle/MenuButton.png", ":/divers/screenTitle/MenuHolding.png");
    quitButton->setIcons(":/divers/screenTitle/LeaveButton.png", ":/divers/screenTitle/LeaveHolding.png");

    // Fixe la taille des boutons
    menuButton->setFixedSize(170, 90);
    quitButton->setFixedSize(180, 90);

    // Centrage des boutons dans des layouts horizontaux
    QHBoxLayout* menuButtonLayout = new QHBoxLayout();
    menuButtonLayout->addStretch();
    menuButtonLayout->addWidget(menuButton);
    menuButtonLayout->addStretch();

    QHBoxLayout* quitButtonLayout = new QHBoxLayout();
    quitButtonLayout->addStretch();
    quitButtonLayout->addWidget(quitButton);
    quitButtonLayout->addStretch();

    // Ajout des layouts boutons au layout principal
    layout->addLayout(menuButtonLayout);
    layout->addLayout(quitButtonLayout);

    layout->setAlignment(Qt::AlignCenter);
    setLayout(layout);

    // Fond transparent
    setStyleSheet("background: transparent;");
    showFullScreen(); /**< Affiche la fenêtre en plein écran */

    // Initialisation du lecteur audio
    player = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    player->setAudioOutput(audioOutput);
    player->setSource(QUrl("qrc:/divers/sfx/gameOverMusic.mp3"));

    // Configuration du volume à partir des paramètres
    int vol = SettingsManager::instance().volume();
    audioOutput->setVolume(vol / 100.0);

    player->play(); /**< Lance la lecture de la musique */

    // Mise à jour du volume en temps réel
    connect(&SettingsManager::instance(), &SettingsManager::volumeChanged,
            this, &GameOver::updateVolume);

    // Connexion des boutons aux slots correspondants
    connect(menuButton, &QPushButton::clicked, this, &GameOver::handleMenuClicked);
    connect(quitButton, &QPushButton::clicked, this, &GameOver::handleQuitClicked);
}

/**
 * @brief Met à jour le volume du son de la musique.
 * @param newVolume Nouveau volume (0-100).
 */
void GameOver::updateVolume(int newVolume)
{
    if (audioOutput)
        audioOutput->setVolume(newVolume / 100.0);
}

/**
 * @brief Applique un style d'icône à un bouton.
 * @param button Pointeur vers le bouton.
 * @param iconPath Chemin de l'icône à appliquer.
 */
void GameOver::applyButtonStyle(QPushButton* button, const QString& iconPath)
{
    QIcon icon(iconPath);
    button->setIcon(icon);
    button->setIconSize(QSize(400, 200));
    button->setFlat(true);
    button->setStyleSheet(R"(
        QPushButton { background-color: transparent; }
    )");
}

/**
 * @brief Slot appelé lors du clic sur le bouton Menu.
 * Ferme la fenêtre GameOver et ouvre la fenêtre Menu.
 */
void GameOver::handleMenuClicked()
{
    if (player) {
        player->stop();
    }
    this->close();
    Menu *menu = new Menu();
    menu->show();
}

/**
 * @brief Dessine le fond personnalisé lors du repaint.
 * @param event Événement de peinture.
 */
void GameOver::paintEvent(QPaintEvent* event)
{
    QWidget::paintEvent(event);
    QPainter painter(this);
    QPixmap background(":/divers/backgrounds/LoseBackground.png");
    painter.drawPixmap(rect(), background);
}

/**
 * @brief Slot appelé lors du clic sur le bouton Quitter.
 * Termine l'application.
 */
void GameOver::handleQuitClicked()
{
    QApplication::quit();
}

/**
 * @brief Destructeur : arrête la musique si elle est en cours.
 */
GameOver::~GameOver()
{
    if (player) player->stop();
}
