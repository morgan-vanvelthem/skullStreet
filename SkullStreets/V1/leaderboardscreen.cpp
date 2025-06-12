//================================================================================
// Titre : gameover.cpp
// Description : Constructeur et méthode de GameOver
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

#include <algorithm>



ImageButton4::ImageButton4(QWidget* parent)
    : QPushButton(parent)
{}

void ImageButton4::setIcons(const QString& normalPath, const QString& hoverPath) {
    normalIcon = QIcon(normalPath);
    hoverIcon = QIcon(hoverPath);
    setIcon(normalIcon);
    setIconSize(QSize(400, 200)); // adapte selon la taille voulue
}

void ImageButton4::enterEvent(QEnterEvent* event) {
    setIcon(hoverIcon);
    QPushButton::enterEvent(event);
}

void ImageButton4::leaveEvent(QEvent* event) {
    setIcon(normalIcon);
    QPushButton::leaveEvent(event);
}


leaderboardScreen::leaderboardScreen(int score, QWidget* parent)
    : QWidget(parent), score(score)
{
    QVBoxLayout* layout = new QVBoxLayout(this);


    // Création et ajout du titre (image)
    leaderboardImage = new QLabel(this);
    QPixmap pixmap(":/divers/screenTitle/LeaderboardTitle.png");
    leaderboardImage->setPixmap(pixmap);
    leaderboardImage->setAlignment(Qt::AlignCenter);
    leaderboardImage->adjustSize();

    layout->addWidget(leaderboardImage, 0, Qt::AlignHCenter);

    // Création des boutons custom
    menuButton = new ImageButton4(this);
    registerButton = new ImageButton4(this);

    // Définir les icônes normal et hover
    menuButton->setIcons(":/divers/screenTitle/MenuButton.png", ":/divers/screenTitle/MenuHolding.png");
    registerButton->setIcons(":/divers/screenTitle/RegisterButton.png", ":/divers/screenTitle/RegisterHolding.png");

    // Fixer la taille des boutons
    menuButton->setFixedSize(170, 90);
    registerButton->setFixedSize(350, 90);

    // Boutons centrés horizontalement
    QHBoxLayout* menuButtonLayout = new QHBoxLayout();
    menuButtonLayout->addStretch();
    menuButtonLayout->addWidget(menuButton);
    menuButtonLayout->addStretch();

    QHBoxLayout* registerButtonLayout = new QHBoxLayout();
    registerButtonLayout->addStretch();
    registerButtonLayout->addWidget(registerButton);
    registerButtonLayout->addStretch();

    layout->addLayout(registerButtonLayout);
    layout->addLayout(menuButtonLayout);

    layout->setAlignment(Qt::AlignCenter);

    setLayout(layout);
    setStyleSheet("background: transparent;");
    showFullScreen(); // test avec show() au lieu de showFullScreen()

    player = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);
    player->setAudioOutput(audioOutput);
    player->setSource(QUrl("qrc:/divers/sfx/winMusic.mp3"));

    int vol = SettingsManager::instance().volume();
    audioOutput->setVolume(vol / 100.0);

    player->play();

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

void leaderboardScreen::updateVolume(int newVolume) {
    if (audioOutput)
        audioOutput->setVolume(newVolume / 100.0);
}

void leaderboardScreen::setupButtons() {
    // Appliquer une image à chaque bouton
    applyButtonStyle(menuButton, ":/divers/screenTitle/PlayButton.png");   // Remplace avec ton chemin
    applyButtonStyle(registerButton, ":/divers/screenTitle/LeaveButton.png");     // Remplace avec ton chemin

    menuButton->setFixedSize(160, 85);
    registerButton->setFixedSize(185, 85);
}

void leaderboardScreen::applyButtonStyle(QPushButton* button, const QString& iconPath) {
    QIcon icon(iconPath);
    button->setIcon(icon);
    button->setIconSize(QSize(400, 200));
    button->setFlat(true);

    button->setStyleSheet(R"(
        QPushButton { background-color: transparent; }
    )");
}




void leaderboardScreen::handleMenuClicked() {
    if (player) {
        player->stop();
    }
    this->close();
    Menu *menu = new Menu();
    menu->show();
}


void leaderboardScreen::paintEvent(QPaintEvent* event) {
    QWidget::paintEvent(event);
    QPainter painter(this);
    QPixmap background(":/divers/backgrounds/leaderboardBackground.png");
    painter.drawPixmap(rect(), background);
}



void leaderboardScreen::handleRegisterClicked() {
    QDialog* dialog = new QDialog(this);
    dialog->setWindowTitle("Register your score");
    dialog->setModal(true);
    dialog->setFixedSize(300, 200);

    QLabel* scoreLabel = new QLabel(QString("Your score : %1").arg(score), dialog);
    QLabel* pseudoLabel = new QLabel("Enter your username :", dialog);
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
            QMessageBox::warning(dialog, "Error", "Enter an username");
            return;
        }

        QFile file("leaderboard.txt");
        if (!file.open(QIODevice::ReadWrite | QIODevice::Text)) {
            QMessageBox::warning(dialog, "Error", "Unable to open leaderboard.txt");
            return;
        }

        QTextStream in(&file);
        QList<QPair<QString, int>> entries;

        // Lecture de toutes les lignes
        while (!in.atEnd()) {
            QString line = in.readLine();
            QStringList parts = line.split(',');
            if (parts.size() == 2) {
                QString name = parts[0].trimmed();
                int sc = parts[1].trimmed().toInt();
                entries.append(qMakePair(name, sc));
            }
        }

        // Ajout de la nouvelle entrée
        entries.append(qMakePair(pseudo, score));

        // Tri décroissant
        std::sort(entries.begin(), entries.end(), [](const auto &a, const auto &b) {
            return a.second > b.second;
        });

        // Repositionne au début et vide le fichier
        file.seek(0);
        file.resize(0);

        QTextStream out(&file);
        for (const auto &entry : entries) {
            out << entry.first << ", " << entry.second << "\n";
        }

        file.close();
        dialog->accept();
    });
};





leaderboardScreen::~leaderboardScreen() {
    if (player) player->stop();
}
