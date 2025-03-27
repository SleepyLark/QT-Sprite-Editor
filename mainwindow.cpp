#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QAction>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow),
    sprite(new Sprite),
    canvas(new Canvas)
{
    ui->setupUi(this);
    //connect(ui->canvas, &Canvas::frameChanged, this, &MainWindow::onFrameChanged);
    connect(ui->actionSave, &QAction::triggered, this, &MainWindow::saveTriggered);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::saveTriggered(){
    dialog = new Dialog(this);
}


