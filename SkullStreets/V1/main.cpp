//================================================================================
// Titre : main.cpp
// Description : Main
//================================================================================

#include <QApplication>
#include "gui.h"
#include "game.h"
#include "menu.h"
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    Menu *menu = new Menu();
    menu->show();
    /*

*/
    return app.exec();
}
