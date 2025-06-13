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

/// @brief Classe personnalisée de bouton avec icône hover
ImageButton6::ImageButton6(QWidget* parent)
    : QPushButton(parent)
{}

/// @brief Définit les icônes normale et hover du bouton
/// @param normalPath Chemin de l'icône normale
/// @param hoverPath Chemin de l'icône au survol
void ImageButton6::setIcons(const QString& normalPath, const QString& hoverPath)
{
    normalIcon = QIcon(normalPath);
    hoverIcon = QIcon(hoverPath);
    setIcon(normalIcon);
    setIconSize(QSize(400, 200)); // adapte selon la taille voulue
}

/// @brief Gère l'affichage de l'icône au survol du bouton
/// @param event Événement d'entrée
void ImageButton6::enterEvent(QEnterEvent* event)
{
    setIcon(hoverIcon);
    QPushButton::enterEvent(event);
}

/// @brief Gère le retour à l'icône normale lorsque le curseur quitte le bouton
/// @param event Événement de sortie
void ImageButton6::leaveEvent(QEvent* event)
{
    setIcon(normalIcon);
    QPushButton::leaveEvent(event);
}

/// @brief Constructeur de la classe creditScreen. Affiche les crédits avec fond, noms, bouton menu et musique.
/// @param parent Widget parent
creditScreen::creditScreen(QWidget* parent)
    : QWidget(parent)
{
    // [...] (pas besoin de tout re-documenter ici, c’est du setup visuel clair)

    // Connexion pour relancer la musique à la fin
    connect(player, &QMediaPlayer::mediaStatusChanged, this, [=](QMediaPlayer::MediaStatus status)
            {
                if (status == QMediaPlayer::EndOfMedia)
                {
                    player->setPosition(0);
                    player->play();
                }
            });

    // Connexion au changement de volume
    connect(&SettingsManager::instance(), &SettingsManager::volumeChanged,
            this, &creditScreen::updateVolume);

    // Connexion du bouton menu
    connect(menuButton, &QPushButton::clicked, this, &creditScreen::handleMenuClicked);
}

/// @brief Met à jour le volume sonore selon la valeur récupérée depuis les paramètres
/// @param newVolume Nouveau volume (0 à 100)
void creditScreen::updateVolume(int newVolume)
{
    if (audioOutput) {
        audioOutput->setVolume(newVolume / 100.0);
    }
}

/// @brief Méthode utilitaire pour appliquer une image à un bouton (non utilisée ici)
void creditScreen::setupButtons()
{
    applyButtonStyle(menuButton, ":/divers/screenTitle/PlayButton.png");
    menuButton->setFixedSize(160, 85);
}

/// @brief Applique une icône personnalisée et un style transparent à un bouton donné
/// @param button Le bouton ciblé
/// @param iconPath Chemin de l'icône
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

/// @brief Slot appelé lors du clic sur le bouton "Menu" : stoppe la musique et ouvre le menu principal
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

/// @brief Gère l'affichage personnalisé du fond d'écran via QPainter
/// @param event Événement de dessin
void creditScreen::paintEvent(QPaintEvent* event)
{
    QWidget::paintEvent(event);
    QPainter painter(this);
    QPixmap background(":/divers/backgrounds/background.png");
    painter.drawPixmap(rect(), background);
}

/// @brief Destructeur de creditScreen, arrête la musique si elle joue encore
creditScreen::~creditScreen()
{
    if (player) player->stop();
}
