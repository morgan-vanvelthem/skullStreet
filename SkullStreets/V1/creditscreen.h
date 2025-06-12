#ifndef CREDITSCREEN_H
#define CREDITSCREEN_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMediaPlayer>
#include <QAudioOutput>

#include <menu.h>


class ImageButton6 : public QPushButton {
    Q_OBJECT
public:
    explicit ImageButton6(QWidget* parent = nullptr);

    void setIcons(const QString& normalPath, const QString& hoverPath);

protected:
    void enterEvent(QEnterEvent* event) override;
    void leaveEvent(QEvent* event) override;

private:
    QIcon normalIcon;
    QIcon hoverIcon;
};

class creditScreen : public QWidget {
    Q_OBJECT

public:
    ImageButton6* menuButton;
    QLabel* creditsImage;
    QLabel* name1;
    QLabel* name2;
    QLabel* name3;
    QLabel* name4;

    explicit creditScreen(QWidget* parent = nullptr);
    ~creditScreen();

    void setupButtons();
    void paintEvent(QPaintEvent *event) override;
    void applyButtonStyle(QPushButton* button, const QString& iconPath);
    QMediaPlayer* player;
    QAudioOutput* audioOutput;

public slots:
    void handleMenuClicked();
    void updateVolume(int newVolume);

};

#endif // CREDITSCREEN_H
