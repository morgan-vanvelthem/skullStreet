//================================================================================
// Titre       : gameover.cpp
// Description : Constructeur et méthodes de la classe leaderboardScreen
//================================================================================

#include "leaderboardscreen.h"
#include "settingsmanager.h"

#include <QFile>
#include <QTextStream>
#include <QMessageBox>
#include <QStandardPaths>
#include <QPair>
#include <QList>
#include <QIcon>
#include <QLineEdit>
#include <QDialog>
#include <QPainter>
#include <QUrl>
#include <QCoreApplication>
#include <QVBoxLayout>
#include <QDir>
#include <QLabel>
#include <QPushButton>

#include <algorithm>

/**
 * @class ImageButton4
 * @brief Bouton personnalisé avec changement d'icône au survol.
 */
ImageButton4::ImageButton4(QWidget* parent)
    : QPushButton(parent)
{}

/**
 * @brief Définit les icônes pour les états normal et hover du bouton.
 * @param normalPath Chemin vers l'icône normale.
 * @param hoverPath Chemin vers l'icône au survol.
 */
void ImageButton4::setIcons(const QString& normalPath, const QString& hoverPath) {
    normalIcon = QIcon(normalPath);
    hoverIcon = QIcon(hoverPath);
    setIcon(normalIcon);
    setIconSize(QSize(400, 200));
}

/**
 * @brief Événement déclenché quand la souris entre sur le bouton.
 * Change l'icône vers celle de survol.
 * @param event Événement d'entrée.
 */
void ImageButton4::enterEvent(QEnterEvent* event) {
    setIcon(hoverIcon);
    QPushButton::enterEvent(event);
}

/**
 * @brief Événement déclenché quand la souris quitte le bouton.
 * Remet l'icône normale.
 * @param event Événement de sortie.
 */
void ImageButton4::leaveEvent(QEvent* event) {
    setIcon(normalIcon);
    QPushButton::leaveEvent(event);
}

/**
 * @class leaderboardScreen
 * @brief Écran affichant le classement et options après la partie.
 */
leaderboardScreen::leaderboardScreen(int score, QWidget* parent)
    : QWidget(parent), score(score)
{
    // Initialisation interface graphique et sons
    QVBoxLayout* layout = new QVBoxLayout(this);

    leaderboardImage = new QLabel(this);
    QPixmap pixmap(":/divers/screenTitle/LeaderboardTitle.png");
    leaderboardImage->setPixmap(pixmap);
    leaderboardImage->setAlignment(Qt::AlignCenter);
    leaderboardImage->adjustSize();
    layout->addWidget(leaderboardImage, 0, Qt::AlignHCenter);

    menuButton = new ImageButton4(this);
    registerButton = new ImageButton4(this);

    menuButton->setIcons(":/divers/screenTitle/MenuButton.png", ":/divers/screenTitle/MenuHolding.png");
    registerButton->setIcons(":/divers/screenTitle/RegisterButton.png", ":/divers/screenTitle/RegisterHolding.png");

    menuButton->setFixedSize(170, 90);
    registerButton->setFixedSize(350, 90);

    QHBoxLayout* registerLayout = new QHBoxLayout();
    registerLayout->addStretch();
    registerLayout->addWidget(registerButton);
    registerLayout->addStretch();

    QHBoxLayout* menuLayout = new QHBoxLayout();
    menuLayout->addStretch();
    menuLayout->addWidget(menuButton);
    menuLayout->addStretch();

    layout->addLayout(registerLayout);
    layout->addLayout(menuLayout);

    layout->setAlignment(Qt::AlignCenter);
    setLayout(layout);
    setStyleSheet("background: transparent;");
    showFullScreen();

    player = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    player->setAudioOutput(audioOutput);
    player->setSource(QUrl("qrc:/divers/sfx/winMusic.mp3"));

    int vol = SettingsManager::instance().volume();
    audioOutput->setVolume(vol / 100.0);

    player->play();

    // Boucle la musique
    connect(player, &QMediaPlayer::mediaStatusChanged, this, [=](QMediaPlayer::MediaStatus status) {
        if (status == QMediaPlayer::EndOfMedia) {
            player->setPosition(0);
            player->play();
        }
    });

    connect(&SettingsManager::instance(), &SettingsManager::volumeChanged,
            this, &leaderboardScreen::updateVolume);

    connect(menuButton, &QPushButton::clicked, this, &leaderboardScreen::handleMenuClicked);
    connect(registerButton, &QPushButton::clicked, this, &leaderboardScreen::handleRegisterClicked);
}

/**
 * @brief Met à jour le volume de la musique.
 * @param newVolume Nouveau volume en pourcentage (0-100).
 */
void leaderboardScreen::updateVolume(int newVolume) {
    if (audioOutput)
        audioOutput->setVolume(newVolume / 100.0);
}

/**
 * @brief Applique un style et une icône à un bouton.
 * @param button Bouton à styliser.
 * @param iconPath Chemin de l'icône.
 */
void leaderboardScreen::applyButtonStyle(QPushButton* button, const QString& iconPath) {
    QIcon icon(iconPath);
    button->setIcon(icon);
    button->setIconSize(QSize(400, 200));
    button->setFlat(true);
    button->setStyleSheet("QPushButton { background-color: transparent; }");
}

/**
 * @brief Gestion du clic sur le bouton Menu.
 * Arrête la musique, ferme cet écran et ouvre le menu principal.
 */
void leaderboardScreen::handleMenuClicked() {
    if (player)
        player->stop();

    this->close();
    Menu* menu = new Menu();
    menu->show();
}

/**
 * @brief Redessine l'écran, notamment le fond.
 * @param event Événement de peinture.
 */
void leaderboardScreen::paintEvent(QPaintEvent* event) {
    QWidget::paintEvent(event);
    QPainter painter(this);
    QPixmap background(":/divers/backgrounds/leaderboardBackground.png");
    painter.drawPixmap(rect(), background);
}

/**
 * @brief Gestion du clic sur le bouton d'enregistrement du score.
 * Ouvre une boîte de dialogue permettant de saisir un pseudo et d'enregistrer le score.
 */
void leaderboardScreen::handleRegisterClicked() {
    QDialog* dialog = new QDialog(this);
    dialog->setWindowTitle("Register your score");
    dialog->setModal(true);
    dialog->setFixedSize(300, 200);

    dialog->setStyleSheet("background-color: white;");

    QLabel* scoreLabel = new QLabel(QString("Your score: %1").arg(score), dialog);
    QLabel* pseudoLabel = new QLabel("Enter your username:", dialog);
    QLineEdit* lineEdit = new QLineEdit(dialog);
    QPushButton* validateButton = new QPushButton("Confirm", dialog);

    QVBoxLayout* layout = new QVBoxLayout(dialog);
    layout->addWidget(scoreLabel);
    layout->addWidget(pseudoLabel);
    layout->addWidget(lineEdit);
    layout->addWidget(validateButton);
    dialog->setLayout(layout);

    connect(validateButton, &QPushButton::clicked, dialog, [=]() {
        QString pseudo = lineEdit->text().trimmed();
        if (pseudo.isEmpty()) {
            QMessageBox::warning(dialog, "Error", "Enter a username");
            return;
        }

        QString baseDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
        QString fullDir = baseDir + "/SkullStreets/V1/divers";
        QDir().mkpath(fullDir);

        QString filePath = fullDir + "/leaderboard.txt";

        QFile file(filePath);
        QList<QPair<QString, int>> entries;

        // Lecture des scores existants
        if (file.exists()) {
            if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
                QMessageBox::warning(dialog, "Error", "Unable to open leaderboard.txt for reading");
                return;
            }
            QTextStream in(&file);
            while (!in.atEnd()) {
                QString line = in.readLine();
                QStringList parts = line.split(',');
                if (parts.size() == 2) {
                    QString name = parts[0].trimmed();
                    int sc = parts[1].trimmed().toInt();
                    entries.append(qMakePair(name, sc));
                }
            }
            file.close();
        }

        // Ajout du nouveau score
        entries.append(qMakePair(pseudo, score));

        // Tri décroissant des scores
        std::sort(entries.begin(), entries.end(), [](const QPair<QString,int> &a, const QPair<QString,int> &b) {
            return a.second > b.second;
        });

        // Réécriture du fichier avec le classement à jour
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QMessageBox::warning(dialog, "Error", "Unable to open leaderboard.txt for writing");
            return;
        }

        QTextStream out(&file);
        for (const auto& entry : entries) {
            out << entry.first << ", " << entry.second << "\n";
        }
        out.flush();
        file.close();

        dialog->accept();
    });

    dialog->exec();
}

/**
 * @brief Destructeur de la classe leaderboardScreen.
 * Arrête la musique si elle joue.
 */
leaderboardScreen::~leaderboardScreen() {
    if (player)
        player->stop();
}
