#ifndef SETTINGSCREEN_H
#define SETTINGSCREEN_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMediaPlayer>
#include <QAudioOutput>

#include <menu.h>

/// @brief Bouton personnalisé avec icônes normales et au survol.
class ImageButton5 : public QPushButton {
    Q_OBJECT
public:
    /// @brief Constructeur du bouton personnalisé.
    /// @param parent Widget parent (optionnel).
    explicit ImageButton5(QWidget* parent = nullptr);

    /// @brief Définit les icônes pour l'état normal et l'état au survol.
    /// @param normalPath Chemin vers l'icône normale.
    /// @param hoverPath Chemin vers l'icône au survol.
    void setIcons(const QString& normalPath, const QString& hoverPath);

protected:
    /// @brief Gère l'événement quand la souris entre dans la zone du bouton.
    /// @param event Événement d'entrée.
    void enterEvent(QEnterEvent* event) override;

    /// @brief Gère l'événement quand la souris quitte la zone du bouton.
    /// @param event Événement de sortie.
    void leaveEvent(QEvent* event) override;

private:
    QIcon normalIcon; ///< Icône en état normal.
    QIcon hoverIcon;  ///< Icône au survol.
};

/// @brief Écran des paramètres de l'application, gestion du volume et navigation.
class settingScreen : public QWidget {
    Q_OBJECT
public:
    ImageButton5* volumeUpButton;   ///< Bouton pour augmenter le volume.
    ImageButton5* volumeDownButton; ///< Bouton pour diminuer le volume.
    ImageButton5* menuButton;       ///< Bouton pour revenir au menu principal.
    QLabel* settingsImage;          ///< Image d'illustration de l'écran paramètres.

    /// @brief Constructeur de l'écran paramètres.
    /// @param parent Widget parent (optionnel).
    explicit settingScreen(QWidget* parent = nullptr);

    /// @brief Destructeur, arrête la musique si elle est en cours.
    ~settingScreen();

    /// @brief Configure et applique les styles aux boutons.
    void setupButtons();

    /// @brief Événement de peinture personnalisé (affiche le fond, etc.).
    /// @param event Événement de peinture.
    void paintEvent(QPaintEvent *event) override;

    /// @brief Applique un style transparent et une icône à un bouton.
    /// @param button Bouton à styliser.
    /// @param iconPath Chemin vers l'icône.
    void applyButtonStyle(QPushButton* button, const QString& iconPath);

private:
    int currentVolume = 50; ///< Volume actuel (0-100).
    QLabel* volumeBar;      ///< Barre graphique représentant le volume.
    QLabel* volumePoint;    ///< Curseur indiquant la position du volume.
    QMediaPlayer* player;   ///< Lecteur audio pour le son.
    QAudioOutput* audioOutput; ///< Sortie audio liée au lecteur.

    /// @brief Met à jour la position graphique du curseur de volume.
    void updateVolumePointPosition();

public slots:
    /// @brief Slot déclenché lors du clic sur le bouton d'augmentation du volume.
    void handleVolumeUpClicked();

    /// @brief Slot déclenché lors du clic sur le bouton de diminution du volume.
    void handleVolumeDownClicked();

    /// @brief Met à jour le volume sonore.
    /// @param newVolume Nouveau volume (0-100).
    void updateVolume(int newVolume);

    /// @brief Slot déclenché lors du clic sur le bouton menu.
    /// Revient à l'écran principal.
    void handleMenuClicked();

};

#endif // SETTINGSCREEN_H
