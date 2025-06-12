#include "gui.h"
#include "game.h"

GUI::GUI(Game* aGame, QWidget *parent)
    : QWidget(parent), game(aGame),
    currentFramePlayer(0), currentDirectionPlayer(0),
    zoomEnabled(false)
{
    // Au lieu de setFixedSize(), on affiche en plein écran
    this->showFullScreen();
    qDebug() << "[GUI::GUI] game pointer =" << game;
    Q_ASSERT(game != nullptr);



    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &GUI::onTimeout);
    timer->start(40);  // Timer à environ 25 fps
}

void GUI::onTimeout()
{
    // Met à jour l’animation des pièges
    // for (Trap* trap : *game->itsTraps) {
    //     trap->updateTrap();
    // }

    if (!keysPressed.isEmpty()) {
        updateScreen();
        update();
    } else {
        update(); // redraw même sans déplacement
    }
}

void GUI::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);

    // 🔁 SAUVEGARDE DU CONTEXTE AVANT TRANSFORMATION
    painter.save();

    // 📐 GESTION DU ZOOM ET CENTRAGE SUR LE JOUEUR
    int zoomFactor = zoomEnabled ? 1 : 3;
    QPointF playerCenter = game->itsPlayer->player.center();

    int halfWidth = width() / (2 * zoomFactor);
    int halfHeight = height() / (2 * zoomFactor);

    qreal translateX = playerCenter.x() - halfWidth;
    if (translateX < 0) translateX = 0;
    if (translateX > game->itsLevelWidth - 2 * halfWidth)
        translateX = game->itsLevelWidth - 2 * halfWidth;

    qreal translateY = playerCenter.y() - halfHeight;
    if (translateY < 0) translateY = 0;
    if (translateY > game->itsLevelBottom - 2 * halfHeight)
        translateY = game->itsLevelBottom - 2 * halfHeight;

    // 📦 APPLIQUE LE ZOOM + DEPLACEMENT
    painter.translate(-translateX * zoomFactor, -translateY * zoomFactor);
    painter.scale(zoomFactor, zoomFactor);

    QPixmap background(":/divers/screenTitle/background_sol.png");

    // Réduit la taille du fond par 4
    // QPixmap scaledBackground = background.scaled(
    //     background.width() / 1,
    //     background.height() / 1,
    //     Qt::IgnoreAspectRatio,
    //     Qt::SmoothTransformation
    //     );

    // Remplit l'écran avec le fond (fixe, non affecté par le zoom)
    for (int x = 0; x < game->itsLevelWidth; x += background.width()) {
        for (int y = 0; y < game->itsLevelBottom; y += background.height()) {
            painter.drawPixmap(x, y, background);
        }
    }

    // 🕹️ DESSIN DE LA SCÈNE
    drawObstacles(&painter);

    drawTraps(&painter);
    drawTestitem(&painter);
    //DrawHitBox(&painter);

    drawEnemies(&painter);
    drawPlayer(&painter);
    painter.restore();

    // 🧾 HUD (sans zoom)
    drawLevel(&painter);
    drawHealthPlayer(&painter);
    drawPlayerScore(&painter);
}


void GUI::keyPressEvent(QKeyEvent *event)
{
    if (!keysPressed.contains(event->key())) {
        keysPressed.insert(event->key());
        update();
    }

    if (event->key() == Qt::Key_A) {
        zoomEnabled = !zoomEnabled;
        update();
        return;
    }

    // if (event->key() == Qt::Key_O) {
    //     qDebug() << "prochain niveau";
    //     game->nextLevel();
    //     return;
    // }

    if (event->key() == Qt::Key_Q)
        game->itsPlayer->direction = Left;
    else if (event->key() == Qt::Key_D)
        game->itsPlayer->direction = Right;
    else if (event->key() == Qt::Key_Z)
        game->itsPlayer->direction = Up;
    else if (event->key() == Qt::Key_S)
        game->itsPlayer->direction = Down;
}

void GUI::keyReleaseEvent(QKeyEvent *event)
{
    keysPressed.remove(event->key());
    update();
}

void GUI::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        int offset = 0;
        int x = game->itsPlayer->playerCoordinates.coordinateX;
        int y = game->itsPlayer->playerCoordinates.coordinateY;
        int w = game->itsPlayer->width;
        int h = game->itsPlayer->height;

        if(game->itsPlayer->damage>=3)
        {
            offset = 20;
        }

        switch (game->itsPlayer->direction) {
        case Left:
            game->itsPlayer->HitBoxAtk = QRect(x-30-offset, y+10, w+20+offset, h-10); //(x - offset, y+20, w, h-30);
            break;
        case Right:
            game->itsPlayer->HitBoxAtk = QRect(x+10, y+10, w+20+offset, h-10);
            break;
        case Up:
            game->itsPlayer->HitBoxAtk = QRect(x, y-20-offset, w, h+10+offset);
            break;
        case Down:
            game->itsPlayer->HitBoxAtk = QRect(x, y+10 , w, h+10+offset);
            break;
        default:
            game->itsPlayer->HitBoxAtk = QRect(x, y, 0, 0);
            break;
        }

        // Mise à jour affichage
        update();
        qDebug() << "HitBoxAtk modifiée:" << game->itsPlayer->HitBoxAtk;

        switch (game->itsPlayer->life) {
        case 3:
            if(game->itsPlayer->damage >=3)
            {
                 game->itsPlayer->sprite.load(":/divers/perso/aveccasque/grand/aveccasque_grand_sword.png");
            }
            else
            {
                game->itsPlayer->sprite.load(":/divers/perso/aveccasque/grand/aveccasque_grand_poing.png");
            }
            break;
        case 2:
            if(game->itsPlayer->damage >=3)
            {
                game->itsPlayer->sprite.load(":/divers/perso/sanscasque/grand/sanscasque_grand_sword.png");
            }
            else {
                game->itsPlayer->sprite.load(":/divers/perso/sanscasque/grand/sanscasque_grand_poing.png");}
        case 1:
            if(game->itsPlayer->damage >=3)
            {
                game->itsPlayer->sprite.load(":/divers/perso/sanscasque/petit/sanscasque_petit_sword.png");
            }
            else{
                game->itsPlayer->sprite.load(":/divers/perso/sanscasque/petit/sanscasque_petit_poing.png");}
            break;
        default:
            break;
        }

        game->itsPlayer->attack(game->itsEnemy);

        // Restaurer après 100 ms (ajuster au besoin)
        QTimer::singleShot(100, this, [=]() {
            game->itsPlayer->HitBoxAtk = QRect(x, y, 0, 0);
            update();
            qDebug() << "HitBoxAtk restaurée:" << game->itsPlayer->HitBoxAtk;
        });
    }
}

void GUI::drawPlayer(QPainter* painter)
{
    int frameWidth = 16;
    int frameHeight = 22;

    QRect src(currentFramePlayer * frameWidth,
              currentDirectionPlayer * frameHeight,
              frameWidth,
              frameHeight);

    int scaleFactor = 3;
    QSize newSize(frameWidth * scaleFactor, frameHeight * scaleFactor);

    QRect dest(game->itsPlayer->player.x(),
               game->itsPlayer->player.y(),
               newSize.width(),
               newSize.height());

    QPixmap scaled = game->itsPlayer->sprite.copy(src).scaled(newSize, Qt::KeepAspectRatio, Qt::FastTransformation);
    painter->drawPixmap(dest.topLeft(), scaled);
}

void GUI::DrawHitBox(QPainter *painter){
    painter->setPen(Qt::transparent);
    painter->setBrush(Qt::SolidPattern);

    // Draw the obstacle rectangle
    painter->drawRect(game->itsPlayer->HitBoxAtk);
}


void GUI::drawObstacles(QPainter* painter)
{

    if (!game) return;
    if (!game->itsObstacle) return;
    if (!game->map) return;  // <-- Protection supplémentaire

    for (Obstacle* obst : game->map->itsObstacles) {
        if (!obst) continue;
        if (obst->itsType == Wall) {
            obst->sprite.load(":/divers/images/spriteWall.png");
            QRect obstacleRect(obst->obstacleCoordinatesX, obst->obstacleCoordinatesY, 100, 100);
            painter->drawPixmap(obstacleRect, obst->sprite);
        }
        else if(obst->itsType == Barrel) {
            obst->sprite.load(":/divers/images/spriteBarrel.png");
            QRect obstacleRect(obst->obstacleCoordinatesX, obst->obstacleCoordinatesY, 50, 50);
            QPixmap scaled = obst->sprite.scaled(obstacleRect.size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
            painter->drawPixmap(obstacleRect.topLeft(), scaled);
        }
        else if(obst->itsType == Door)
        {
            QRect obstacleRect2(obst->obstacleCoordinatesX, obst->obstacleCoordinatesY, 100, 200);
            QPixmap scaled = obst->sprite.scaled(obstacleRect2.size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
            painter->drawPixmap(obstacleRect2.topLeft(), scaled);
        }
        else if(obst->itsType == FDoor)
        {
            QRect finalDoorRect(obst->obstacleCoordinatesX, obst->obstacleCoordinatesY, 100, 200);
            QPixmap scaled = obst->sprite.scaled(finalDoorRect.size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
            painter->drawPixmap(finalDoorRect.topLeft(), scaled);
        }
        else if(obst->itsType == ReversedFDoor)
        {
            QRect reversedFinalDoorRect(obst->obstacleCoordinatesX, obst->obstacleCoordinatesY, 100, 200);
            QPixmap scaled = obst->sprite.scaled(reversedFinalDoorRect.size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
            painter->drawPixmap(reversedFinalDoorRect.topLeft(), scaled);
        }
        else if(obst->itsType == Win)
        {
            QRect youWinRect(obst->obstacleCoordinatesX, obst->obstacleCoordinatesY, 1920, 1080);
            QPixmap scaled = obst->sprite.scaled(youWinRect.size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
            painter->drawPixmap(youWinRect.topLeft(), scaled);
        }
        else if(obst->itsType == Lose)
        {
            QRect youLoseRect(obst->obstacleCoordinatesX, obst->obstacleCoordinatesY, 1920, 1080);
            QPixmap scaled = obst->sprite.scaled(youLoseRect.size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
            painter->drawPixmap(youLoseRect.topLeft(), scaled);
        }
        else if(obst->itsType == LeaderboardArrow)
        {
            QRect leaderboardArrowRect(obst->obstacleCoordinatesX, obst->obstacleCoordinatesY, 1280, 720);
            QPixmap scaled = obst->sprite.scaled(leaderboardArrowRect.size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
            painter->drawPixmap(leaderboardArrowRect.topLeft(), scaled);
        }
        else if(obst->itsType == MenuArrow)
        {
            QRect menuArrowRect(obst->obstacleCoordinatesX, obst->obstacleCoordinatesY, 1280, 720);
            QPixmap scaled = obst->sprite.scaled(menuArrowRect.size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
            painter->drawPixmap(menuArrowRect.topLeft(), scaled);
        }
        else if(obst->itsType == EndScreenArrow)
        {
            QRect endScreenArrowRect(obst->obstacleCoordinatesX, obst->obstacleCoordinatesY, 1280, 720);
            QPixmap scaled = obst->sprite.scaled(endScreenArrowRect.size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
            painter->drawPixmap(endScreenArrowRect.topLeft(), scaled);
        }
    }
}

void GUI::drawEnemies(QPainter* painter)
{
    if (!game || !game->itsEnemy || !painter || game->isGameOver || game->itsEnemy->empty())
        return;

    qDebug() << "drawEnemies called with" << game->itsEnemy->size() << "enemies";

   for (Enemy* enemy : *game->itsEnemy) {
        // Vérifie que le pointeur de l'ennemi est valide
        if (!enemy)
            continue;

        // Vérifie que c'est bien un ennemi du type Enemy1 et qu'il n'est pas mort
        if (!enemy->isDead) {
            static QPixmap spriteSheet;

            // Chargement du spritesheet (image contenant toutes les animations)
            if (enemy->type == Enemy1)
            {
                spriteSheet.load(":/divers/images/skeleton.png");
            }
            else if (enemy->type == Enemy2)
            {
                spriteSheet.load(":/divers/images/skeleton2.png");
            }
            else if (enemy->type == Enemy3)
            {
                spriteSheet.load(":/divers/images/skeleton3.png");
            }
            else if (enemy->type == Boss)
            {
                spriteSheet.load(":/divers/images/Spriteboss.png");
            }
            int frameWidth = enemy->width;
            int frameHeight = enemy->height;

            // Éviter les divisions ou accès invalides si les tailles sont nulles
            if (frameWidth <= 0 || frameHeight <= 0)
                continue;

            // Ligne du spritesheet à utiliser selon la direction de l'ennemi
            int row = 0;
            if (abs(enemy->directionX) > abs(enemy->directionY)) {
                row = (enemy->directionX > 0) ? 3 : 2; // droite ou gauche
            } else {
                row = (enemy->directionY > 0) ? 0 : 1; // bas ou haut
            }

            // Numéro de la colonne (frame d'animation en cours)
            int column = enemy->currentFrame;

            // Vérifie que la frame demandée n'est pas en dehors de l'image (optionnel)
            if (column < 0 || column * frameWidth >= spriteSheet.width())
                continue;

            // Crée un rectangle de découpe pour la frame dans le spritesheet
            QRect sourceRect(column * frameWidth, row * frameHeight, frameWidth, frameHeight);

            // Découpe la frame depuis le spritesheet
            QPixmap frame = spriteSheet.copy(sourceRect);

            // Agrandir l'image pour qu'elle soit visible à l'écran (x3)
            QPixmap scaledFrame = frame.scaled(
                frameWidth * 3, frameHeight * 3,
                Qt::KeepAspectRatio,
                Qt::FastTransformation
                );

            // Calculer la position pour centrer l'image sur l'ennemi
            int x = enemy->enemyCoordinates.coordinateX - (scaledFrame.width() - frameWidth) / 2;
            int y = enemy->enemyCoordinates.coordinateY - (scaledFrame.height() - frameHeight) / 2;

            // Afficher l'image à l'écran
            painter->drawPixmap(x, y, scaledFrame);
        }
    }
}




void GUI::drawTraps(QPainter* painter)
{

    if (gameOverShown) return;
    if (!game || !game->map || game->map->itsTraps.empty()) return;

    for (Trap* trap : game->map->itsTraps)
    {
        if (!trap) continue;


        if (trap->width <= 0 || trap->height <= 0)
            continue; // Ignore les pièges avec des dimensions invalides

        // Chargement du sprite selon le type, si nécessaire
        if (trap->sprite.isNull())
        {
            switch (trap->type)
            {
            case FlamethrowerLeft:
                trap->sprite.load(":/divers/images/Sprite_TrapFireLeft.png");
                break;
            case FlamethrowerRight:
                trap->sprite.load(":/divers/images/Sprite_TrapFireRight.png");
                break;
            case FlamethrowerUp:
                trap->sprite.load(":/divers/images/Sprite_TrapFireUp.png");
                break;
            case FlamethrowerDown:
                trap->sprite.load(":/divers/images/Sprite_TrapFireDown.png");
                break;
            case Spikes:
                trap->sprite.load(":/divers/images/spriteSpikes.png");
                break;
            case Trapdoor:
                trap->sprite.load(":/traps/images/trapdoor.png");
                break;
            default:
                continue; // Type inconnu, on ignore
            }
        }

        // Définition de la zone de dessin
        QRect dest(trap->trapCoordinatesX, trap->trapCoordinatesY, trap->width, trap->height);

        // Dimensions d'une frame (pour les animations)
        int frameCount = 8;
        int frameWidth = trap->sprite.width() / frameCount;
        int frameHeight = trap->sprite.height();

        if (frameWidth <= 0 || frameHeight <= 0)
            continue; // Dimensions invalides

        if (trap->type == FlamethrowerRight || trap->type == FlamethrowerLeft
            || trap->type == FlamethrowerUp || trap->type == FlamethrowerDown)
        {
            QRect src(trap->currentFrameTrapF * frameWidth, 0, frameWidth, frameHeight);
            QPixmap frame = trap->sprite.copy(src).scaled(dest.size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
            painter->drawPixmap(dest.topLeft(), frame);
        }
        else if (trap->type == Spikes)
        {
            QRect destS(trap->trapCoordinatesX, trap->trapCoordinatesY, 100, 100);
            QRect src(trap->currentFrameTrapS * frameWidth, 0, frameWidth, frameHeight);
            QPixmap frame = trap->sprite.copy(src).scaled(destS.size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
            painter->drawPixmap(destS.topLeft(), frame);
        }
        else
        {
            // Piège statique
            QPixmap scaled = trap->sprite.scaled(dest.size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
            painter->drawPixmap(dest.topLeft(), scaled);
        }
    }
}





void GUI::drawHealthPlayer(QPainter* painter)
{
    if (!game || !game->itsPlayer)
        return;

    const int iconSize = 40;   // taille des icônes (cœur)
    const int spacing = 10;    // espacement entre les icônes
    const int startX = 20;     // aligné avec drawLevel (même marge à gauche)
    const int startY = 70;     // un peu en dessous du texte "Level"

    static QPixmap heartPixmap(":/divers/images/Heart.png"); // chemin à adapter

    // dessiner les cœurs
    int lives = game->itsPlayer->life;
    for (int i = 0; i < lives; ++i)
    {
        int x = startX + i * (iconSize + spacing);
        painter->drawPixmap(QRect(x, startY, iconSize, iconSize), heartPixmap);
    }
    // Dessiner la clé et SpeedBuff comme avant, sous les vies
    int iconX = startX;
    int iconY = startY + iconSize + spacing;


        if (game->itsPlayer->PLayerkey)
        {
            static QPixmap keyPixmap(":/divers/images/Key.png");
            if (!keyPixmap.isNull())
            {
                painter->drawPixmap(QRect(iconX, iconY, iconSize, iconSize), keyPixmap);
            }
            iconY += iconSize + spacing;
        }

        if (game->itsPlayer->speedGiven)
        {
            static QPixmap speedPixmap(":/divers/images/Nike.png");
            if (!speedPixmap.isNull())
            {
                painter->drawPixmap(QRect(iconX, iconY, iconSize, iconSize), speedPixmap);
            }
            iconY += iconSize + spacing;
        }

        if (game->itsPlayer->swordGiven)
        {
            static QPixmap swordPixmap(":/divers/images/sword.png");
            if (!swordPixmap.isNull())
            {
                painter->drawPixmap(QRect(iconX, iconY, iconSize, iconSize), swordPixmap);
            }
        }
}

void GUI::drawPlayerScore(QPainter* painter) {
    if (!game)
        return;

    QString scoreText = QString("Score: %1").arg(game->itsPlayerScore);

    QFont font = painter->font();
    font.setPointSize(24);
    font.setBold(true);
    painter->setFont(font);

    int textWidth = painter->fontMetrics().horizontalAdvance(scoreText);
    int margin = 100;
    int x = width() - textWidth - margin;
    int y = 40;

    // Contour noir en dessinant plusieurs fois le texte autour
    painter->setPen(Qt::black);
    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            if (dx != 0 || dy != 0)
                painter->drawText(x + dx, y + dy, scoreText);
        }
    }

    // Texte principal en blanc
    painter->setPen(Qt::white);
    painter->drawText(x, y, scoreText);
}




void GUI::drawLevel(QPainter* painter) {
    if (!game)
        return;

    QString levelText = QString("Level %1").arg(game->currentLevel);

    QFont font = painter->font();
    font.setPointSize(24);  // taille du texte
    font.setBold(true);
    painter->setFont(font);

    int x = 20;
    int y = 40;

    // Contour noir (effet d'ombre/bordure)
    painter->setPen(Qt::black);
    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            if (dx != 0 || dy != 0)
                painter->drawText(x + dx, y + dy, levelText);
        }
    }

    // Texte principal en blanc
    painter->setPen(Qt::white);
    painter->drawText(x, y, levelText);
}


void GUI::drawTestitem(QPainter *painter)
{
    for (Item* item : *game->itsItems)
    {
        QPixmap pixmap;

        qDebug() << "Item trouvé avec type =" << item->type;


        switch (item->type)
        {
        case 0:
            pixmap.load(":/divers/images/helmet.png");
            qDebug() << "pixmap helmet";
            break;
        case 4:
            pixmap.load(":/divers/images/Key.png");
            break;
        case 3:
            pixmap.load(":/divers/images/Nike.png");
            break;
        case 2:
            pixmap.load(":/divers/images/sword.png");
            break;
        case 1:
            pixmap.load(":/divers/images/health.png"); // à toi de mettre l’image si tu veux
            break;
        default:
            continue; // si item inconnu, on ne dessine rien
        }
        if (!pixmap.isNull())
        {
            QRect itemRect(item->Ix, item->Iy, 50, 50);
            QPixmap scaled = pixmap.scaled(itemRect.size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
            painter->drawPixmap(itemRect.topLeft(), scaled);
            qDebug() << "[DEBUG] Dessin item en" << item->Ix << item->Iy;
        }
        else
        {
            qDebug() << "[DEBUG] ERREUR : image non chargée pour type" << item->type;
        }
    }
}


void GUI::updateScreen()
{
    if (gameOverShown) return;
    update();

    if (keysPressed.isEmpty())
        return;

    if (keysPressed.contains(Qt::Key_Q))
        game->itsPlayer->direction = Left;
    else if (keysPressed.contains(Qt::Key_D))
        game->itsPlayer->direction = Right;
    else if (keysPressed.contains(Qt::Key_Z))
        game->itsPlayer->direction = Up;
    else if (keysPressed.contains(Qt::Key_S))
        game->itsPlayer->direction = Down;
    else
        return;

    for (Item* item : *game->itsItems)
    {
        item->CollisionPlayer(*game->itsPlayer);
    }

    game->itsPlayer->move(game->itsPlayer->direction, game->map->itsObstacles);

    switch (game->itsPlayer->direction)
    {
    case Left: currentDirectionPlayer = 2; break;
    case Right: currentDirectionPlayer = 3; break;
    case Up: currentDirectionPlayer = 1; break;
    case Down: currentDirectionPlayer = 0; break;
    case NoDirection:break;
    }


    if ((game->map->getMapPath() == ":/divers/mapWin.txt") && !zoomEnabled)
    {
        zoomEnabled = !zoomEnabled;
    }

    currentFramePlayer = (currentFramePlayer + 1) % 4;

    int x = game->itsPlayer->playerCoordinates.coordinateX;
    int y = game->itsPlayer->playerCoordinates.coordinateY;

    switch (game->itsPlayer->direction)
    {
    case Left:
        game->itsPlayer->HitBoxAtk = QRect(x, y, 0, 0);
        break;
    case Right:
        game->itsPlayer->HitBoxAtk = QRect(x, y, 0, 0);
        break;
    case Up:
        game->itsPlayer->HitBoxAtk = QRect(x,y, 0, 0);
        break;
    case Down:
        game->itsPlayer->HitBoxAtk = QRect(x, y, 0, 0);
        break;
    case NoDirection:
        break;
    }


    game->nextLevel();
}
