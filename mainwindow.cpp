#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QAction>
#include <QDebug>

using std::string;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow),
    sprite(new Sprite),
    canvas(new Canvas)
{
    ui->setupUi(this);
    //connect(ui->canvas, &Canvas::frameChanged, this, &MainWindow::onFrameChanged);
    connect(ui->actionSave, &QAction::triggered, this, &MainWindow::saveTriggered);
    // connect(dialog, &Dialog::fileNameSent, sprite, &Sprite::saveSprite);

    // fall back if dialog to sprite direct connect does not work.
    connect(dialog, &Dialog::fileNameSent, this, &MainWindow::handleFileName);
    connect(this, &MainWindow::spriteSave, sprite, &Sprite::saveSprite);
}

MainWindow::~MainWindow()
{
    delete ui;
}

//fallback code
void MainWindow::saveTriggered(){
    dialog = new Dialog(this);
    dialog->exec();
}

void MainWindow::handleFileName(const QString& fileName){
    emit spriteSave(fileName);

}


