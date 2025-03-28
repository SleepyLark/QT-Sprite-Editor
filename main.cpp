#include "mainwindow.h"
#include "sprite.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Sprite m(nullptr);
    MainWindow w(&m);
    w.show();
    return a.exec();
}
