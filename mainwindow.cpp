#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    //connect(ui->canvas, &Canvas::frameChanged, this, &MainWindow::onFrameChanged);
}

MainWindow::~MainWindow()
{
    delete ui;
}


