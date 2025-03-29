#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QAction>
#include <QDebug>
#include <QFileDialog>


using std::string;

MainWindow::MainWindow(Sprite* model, QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::MainWindow),
    canvas(new Canvas)
{
    ui->setupUi(this);
    //connect(ui->canvas, &Canvas::frameChanged, this, &MainWindow::onFrameChanged);

    connect(ui->actionSave, &QAction::triggered, this, &MainWindow::saveTriggered);
    connect(this, &MainWindow::spriteSave, model, &Sprite::saveSprite);

    connect(ui->actionLoad, &QAction::triggered, this, &MainWindow::loadTriggered);
    connect(this, &MainWindow::spriteLoad, model, &Sprite::loadSprite);

    //should these be using model from above or sprite from the .h file
    //Slots/Signals for checking if a sprite has been changed to trigger save dialog.
    connect(this, &MainWindow::requestChangedStatus, model, &Sprite::changedStatusRequested);
    connect(model, &Sprite::hasChanged, this, &MainWindow::changedStatus);

    connect(ui->actionNew, &QAction::triggered, this, &MainWindow::newTriggered);
    connect(this,&MainWindow::spriteNew, model, &Sprite::newSpriteRequested);


    // Connect UI buttons directly to tool selection
    connect(ui->brushButton, &QPushButton::clicked, [=]() { onToolSelected(DrawingToolBar::Brush); });
    connect(ui->eraserButton, &QPushButton::clicked, [=]() { onToolSelected(DrawingToolBar::Eraser); });
    connect(ui->paintBucketButton, &QPushButton::clicked, [=]() { onToolSelected(DrawingToolBar::ColorBucket); });
    connect(ui->eyeDropperButton, &QPushButton::clicked, [=]() { onToolSelected(DrawingToolBar::ColorPicker); });
    connect(ui->drawRectangleButton, &QPushButton::clicked, [=]() { onToolSelected(DrawingToolBar::Rectangle); });
    connect(ui->drawCircleButton, &QPushButton::clicked, [=]() { onToolSelected(DrawingToolBar::Circle); });

    connect(ui->colorPickerButton, &QPushButton::clicked, [=]() {
        QColor color = QColorDialog::getColor(Qt::white, this, "Select Color");
        if (color.isValid()) {
            onColorChanged(color);  // Call your existing slot directly
        }
    });

}

MainWindow::~MainWindow()
{
    delete ui;
}

//Look into using the QFileDialog instead of a separate dialog box. AcceptMode of QFileDialog might allow you to save.
void MainWindow::saveTriggered(){
    QString fileName = QFileDialog::getSaveFileName(
        this,
        "Save File",
        "",
        "Sprite Files (*.spp)"); //File Filter

    if(!fileName.isEmpty()){
        emit spriteSave(fileName);
    }
}

void MainWindow::loadTriggered(){
    emit requestChangedStatus();
    if(changed){
        saveTriggered();
    }
    changed = !changed;

    QFileDialog loadDialog(this);
    loadDialog.setFileMode(QFileDialog::ExistingFile);
    loadDialog.setNameFilter("Sprite Files (*.spp)");

    if(loadDialog.exec() == QDialog::Accepted){
        QStringList selectedFiles = loadDialog.selectedFiles();
        if(!selectedFiles.isEmpty()){
            emit spriteLoad(selectedFiles[0]);
        }
    }
}

void MainWindow::newTriggered(){
    emit requestChangedStatus();
    if(changed){
        saveTriggered();
    }
    changed = !changed;

    Dialog dialog(this);
    int result = dialog.exec();
    if(result == QDialog::Accepted){
        int height = dialog.getHeight();
        int width = dialog.getWidth();
        qDebug() << "Height: " << height << " Width: " << width;
        emit spriteNew(height, width);
    }


}


void MainWindow::onToolSelected(DrawingToolBar::ToolType tool) {
    // Testing To see if the other buttons work
    qDebug() << "Selected Tool: " << tool;
}

void MainWindow::onColorChanged(const QColor &color) {
    // Testing to see if the color is selected. It gives a hexadecimal number for the color id
    qDebug() << "Selected Color: " << color.name();
}

void MainWindow::changedStatus(bool changed){
    this->changed = changed;
}



