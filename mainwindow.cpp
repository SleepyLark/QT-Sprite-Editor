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
    connect(ui->actionLoad, &QAction::triggered, this, &MainWindow::loadTriggered);
    connect(dialog, &Dialog::fileNameSent, model, &Sprite::saveSprite);

    // fall back if dialog to sprite direct connect does not work.
    // connect(dialog, &Dialog::fileNameSent, this, &MainWindow::handleFileName);
    // connect(this, &MainWindow::spriteSave, model, &Sprite::saveSprite);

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
    dialog = new Dialog(this);
    dialog->exec();
}

void MainWindow::loadTriggered(){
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


// void MainWindow::handleFileName(const QString& fileName){
//     emit spriteSave(fileName);
// }

void MainWindow::onToolSelected(DrawingToolBar::ToolType tool) {
    // Testing To see if the other buttons work
    qDebug() << "Selected Tool: " << tool;
}

void MainWindow::onColorChanged(const QColor &color) {
    // Testing to see if the color is selected. It gives a hexadecimal number for the color id
    qDebug() << "Selected Color: " << color.name();
}



