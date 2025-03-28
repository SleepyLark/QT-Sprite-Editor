#include "mainwindow.h"
#include "sprite.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Sprite m(nullptr);
    MainWindow w(&m);
    w.show();

    //m.loadSprite(QString("test.spp"));

    m.saveSprite(QString("test2"));

    return a.exec();
}
