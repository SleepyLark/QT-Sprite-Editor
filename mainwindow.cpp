#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QAction>
#include <QDebug>
#include <QFileDialog>


using std::string;

MainWindow::MainWindow(Sprite* model, QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::MainWindow),
    lastColor1(Qt::white),  // Start with white as default color
    lastColor2(Qt::white),
    dialog(new Dialog(this))
{
    model->setHeight(32);
    model->setWidth(32);
    model->addFrame();
    ui->setupUi(this);

    ui->canvas->setFrame(model->getFrame(0));
    //connect(ui->canvas, &Canvas::frameChanged, this, &MainWindow::onFrameChanged);

    connect(ui->actionSave, &QAction::triggered, this, &MainWindow::saveTriggered);
    connect(ui->actionLoad, &QAction::triggered, this, &MainWindow::loadTriggered);
    connect(dialog, &Dialog::fileNameSent, model, &Sprite::saveSprite);

    // fall back if dialog to sprite direct connect does not work.
    // connect(dialog, &Dialog::fileNameSent, this, &MainWindow::handleFileName);
    // connect(this, &MainWindow::spriteSave, model, &Sprite::saveSprite);


    ui->brushButton->setIcon(QIcon(":/icons/paintbrush-solid.svg"));
    ui->brushButton->setIconSize(QSize(32, 32));

    ui->eraserButton->setIcon(QIcon(":/icons/eraser-solid.svg"));
    ui->eraserButton->setIconSize(QSize(32, 32));

    ui->paintBucketButton->setIcon(QIcon(":/icons/fill-solid.svg"));
    ui->paintBucketButton->setIconSize(QSize(32, 32));

    ui->eyeDropperButton->setIcon(QIcon(":/icons/eye-dropper-solid.svg"));
    ui->eyeDropperButton->setIconSize(QSize(32, 32));

    ui->drawRectangleButton->setIcon(QIcon(":/icons/square-regular.svg"));
    ui->drawRectangleButton->setIconSize(QSize(32, 32));

    ui->drawCircleButton->setIcon(QIcon(":/icons/circle-regular.svg"));
    ui->drawCircleButton->setIconSize(QSize(32, 32));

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

    if (color.isValid()) {
        lastColor2 = lastColor1;  // Move old color to lastColor2
        lastColor1 = color;       // Set new color

        qDebug() << "Selected Color: " << color.name();
        qDebug() << "Last Color 1: " << lastColor1.name();
        qDebug() << "Last Color 2: " << lastColor2.name();

        // Optionally update buttons if you have UI elements for the colors
        ui->colorHistoryButton1->setStyleSheet("background-color: " + lastColor1.name());
        ui->colorHistoryButton2->setStyleSheet("background-color: " + lastColor2.name());
    }
}
