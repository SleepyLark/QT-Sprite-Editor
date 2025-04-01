/**
 * This class is the main point for the Sprite Editor
 * It connects all of the classes involved with the view with classes invovled with the model,
 * and sends data between them. This class also handles data processing between the view and model
 *
 * Last Modified March 31st 2025
 *
 * Reviewed by Teagan Matthews
 */
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QAction>
#include <QFileDialog>
#include <QVBoxLayout>
#include <QPixmap>
#include <QGraphicsBlurEffect>
#include <QButtonGroup>
#include <vector>

using std::string;
using std::vector;

MainWindow::MainWindow(Sprite* model, QWidget *parent)
    : QMainWindow(parent),
    ui(new Ui::MainWindow),
    sprite(model),
    lastColorLeft(Qt::black),
    lastColorRight(Qt::white),
    projectName("Untitled"),
    currentFrameIndex(0),
    totalFramesInSprite(1)
{
    ui->setupUi(this);
    // set up font
    this->setFont(QFont("Segoe UI", 12));

    // Create a background widget for the dark gradient and blur effect.
    backgroundWidget = new QWidget(this);
    backgroundWidget->setObjectName("backgroundWidget");
    backgroundWidget->setGeometry(this->rect());

    // Create a dark gradient for the background
    QLinearGradient gradient(0, 0, width(), height());
    gradient.setColorAt(0, QColor("#0E131F")); // dark blue
    gradient.setColorAt(1, QColor("#000000"));  // black

    QPalette bgPal;
    bgPal.setBrush(QPalette::Window, QBrush(gradient));
    backgroundWidget->setAutoFillBackground(true);
    backgroundWidget->setPalette(bgPal);

    // Apply a blur effect to the background widget.
    QGraphicsBlurEffect *blurEffect = new QGraphicsBlurEffect(this);
    blurEffect->setBlurRadius(15);
    backgroundWidget->setGraphicsEffect(blurEffect);
    backgroundWidget->lower();

    // QFrame container
    ui->containerWidget->setStyleSheet("QFrame { background-color: #38405F; }");

    // Tool Buttons inside the frame
    QString toolButtonStyle = R"(
        QPushButton
        {
            background-color: #EBEBEB;
            color: #000000;
            border: none;
            padding: 8px;
        }
        QPushButton:hover
        {
            background-color: #dcdcdc;
        }
    )";
    ui->brushButton->setStyleSheet(toolButtonStyle);
    ui->eraserButton->setStyleSheet(toolButtonStyle);
    ui->paintBucketButton->setStyleSheet(toolButtonStyle);
    ui->eyeDropperButton->setStyleSheet(toolButtonStyle);
    ui->drawRectangleButton->setStyleSheet(toolButtonStyle);
    ui->drawCircleButton->setStyleSheet(toolButtonStyle);

    // Play/Pause button
    QString ButtonStyle = R"(
        QPushButton
        {
            background-color: #2D344D;
            color: #EBEBEB;
            border: none;
            padding: 8px 16px;
            min-height: 30px;
            MIN-WIDTH: 90px;
        }
        QPushButton:hover
        {
            background-color: #8B96BB;
        }
    )";
    ui->playPauseButton->setStyleSheet(ButtonStyle);
    ui->addFrameButton->setStyleSheet(ButtonStyle);
    ui->removeFrameButton->setStyleSheet(ButtonStyle);
    ui->onionLayersButton->setStyleSheet(ButtonStyle);

    // FPS Slider
    QString sliderStyle = R"(
        QSlider::groove:horizontal
        {
            background: #2D344D;
            height: 8px;
            border-radius: 2px;
        }
        QSlider::handle:horizontal
        {
            background: #EBEBEB;
            border: 2px solid #38405F;
            width: 18px;
            height: 18px;
            margin: -5px 0;
            border-radius: 2px;
        }
    )";
    ui->fpsSlider->setStyleSheet(sliderStyle);


    connect(ui->actionSave, &QAction::triggered, this, &MainWindow::saveTriggered);
    connect(this, &MainWindow::spriteSave, model, &Sprite::saveSprite);

    connect(ui->actionLoad, &QAction::triggered, this, &MainWindow::loadTriggered);
    connect(this, &MainWindow::spriteLoad, model, &Sprite::loadSprite);

    connect(this, &MainWindow::requestChangedStatus, model, &Sprite::changedStatusRequested);
    connect(model, &Sprite::hasChanged, this, &MainWindow::changedStatus);

    connect(ui->actionNew, &QAction::triggered, this, &MainWindow::newTriggered);
    connect(this,&MainWindow::spriteNew, model, &Sprite::newSpriteRequested);

    connect(ui->indexSelector,&QSpinBox::valueChanged, this, &MainWindow::selectFrame);
    connect(this, &MainWindow::updateFrameIndex, model, &Sprite::updateIndex);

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

    ui->onionLayersButton->setCheckable(true);

    // Connect UI buttons directly to tool selection
    connect(ui->brushButton, &QPushButton::clicked, this, [this]() { ui->canvas->setTool(Tool::Pencil); });
    connect(ui->eraserButton, &QPushButton::clicked, this, [this]() { ui->canvas->setTool(Tool::Eraser); });
    connect(ui->drawCircleButton, &QPushButton::clicked, this, [this]() { ui->canvas->setTool(Tool::Circle); });
    connect(ui->drawRectangleButton, &QPushButton::clicked, this, [this]() { ui->canvas->setTool(Tool::Rectangle); });
    connect(ui->eyeDropperButton, &QPushButton::clicked, this, [this]() { ui->canvas->setTool(Tool::Eyedropper); });
    connect(ui->paintBucketButton, &QPushButton::clicked, this, [this]() { ui->canvas->setTool(Tool::PaintBucket); });

    // Ensure both buttons are checkable.
    ui->colorHistoryButton1->setCheckable(true);
    ui->colorHistoryButton2->setCheckable(true);

    connect(ui->colorHistoryButton1, &QPushButton::clicked, this, &MainWindow::swapToLastColorLeft);
    connect(ui->colorHistoryButton2, &QPushButton::clicked, this, &MainWindow::swapToLastColorRight);

    // Create a QButtonGroup to enforce that only one is checked at a time.
    QButtonGroup *colorGroup = new QButtonGroup(this);
    colorGroup->setExclusive(true);
    colorGroup->addButton(ui->colorHistoryButton1, 1);
    colorGroup->addButton(ui->colorHistoryButton2, 2);

    // Set initial background styles (preserving the QSS rule for the checked state).
    ui->colorHistoryButton1->setStyleSheet(
        QString("QPushButton { background-color: %1; border: none; } "
                "QPushButton:checked { border: 2px solid yellow; }")
            .arg(lastColorLeft.name()));
    ui->colorHistoryButton2->setStyleSheet(
        QString("QPushButton { background-color: %1; border: none; } "
                "QPushButton:checked { border: 2px solid yellow; }")
            .arg(lastColorRight.name()));

    connect(ui->canvas, &Canvas::colorPicked, this, &MainWindow::onEyedropperColorPicked);

    connect(this, &MainWindow::colorChanged, ui->canvas, &Canvas::setColor);

    connect(ui->onionLayersButton, &QPushButton::toggled, this, [=](bool checked)
    {
        if (checked)
        {
            ui->onionLayersButton->setText("Layers Enabled");
            ui->canvas->toggleShowOnionLayer(true);
        } else
        {
            ui->onionLayersButton->setText("Layers Disabled");
            ui->canvas->toggleShowOnionLayer(false);
        }
    });

    connect(ui->pixelSizeComboBox, &QComboBox::currentTextChanged, this, [=](QString text)
    {
        ui->canvas->setPenSize(text.toInt());
    });

    connect(ui->onionLayerSpinBox, &QSpinBox::valueChanged, this, &MainWindow::handleOnionLayerInput);

    connect(ui->colorPickerButton, &QPushButton::clicked, [=]()
    {
        QColor color = QColorDialog::getColor(Qt::white, this, "Select Color");
        if (color.isValid())
        {
            onColorChanged(color, false, false);  // Call your existing slot directly
        }
    });

    // Connect the  FPS slider's valueChanged signal to update the label.
    connect(ui->fpsSlider, &QSlider::valueChanged, this, [=](int value)
    {
        ui->fpsLabel->setText(QString::number(value) + " FPS");
    });


    // Instantiate AnimationPreview by passing the QGraphicsView pointer from the UI.
    animationPreview = new AnimationPreview(sprite, ui->previewDisplay, this);

    // Style the preview display (QGraphicsView)
    ui->previewDisplay->setStyleSheet(
        "QGraphicsView "
        "{"
        "   border: 1px solid #cccccc;"
        "   border-radius: 4px;"
        "   background-color: #f9f9f9;"
        "}"
        );

    // Set the FPS slider to only accept values from 1 to 60.
    ui->fpsSlider->setRange(1, 60);

    //sets the Preview Window to be centered and turn off the scroll bar that was always persent.
    ui->previewDisplay->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->previewDisplay->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    ui->previewDisplay->setAlignment(Qt::AlignCenter);

    // Ensure the QGraphicsView has a scene.
    if (!ui->previewDisplay->scene())
        ui->previewDisplay->setScene(new QGraphicsScene(this));
    QGraphicsScene* scene = ui->previewDisplay->scene();
    scene->clear();
    scene->addRect(ui->previewDisplay->rect(), QPen(Qt::blue));

    // Connect MainWindow UI controls to AnimationPreview slots.
    connect(ui->playPauseButton, &QPushButton::clicked, this, [this]()
    {
        animationPreview->togglePlayPause();
        if (animationPreview->getIsPlaying())
        {
            ui->playPauseButton->setText("Stop Preview");
        } else
        {
            ui->playPauseButton->setText("Play Preview");
        }
    });

    connect(ui->fpsSlider, &QSlider::valueChanged,
            animationPreview, &AnimationPreview::setFPS);

    connect(ui->addFrameButton, &QPushButton::clicked, model, &Sprite::addFrameRequested);
    connect(ui->addFrameButton, &QPushButton::clicked, this, &MainWindow::frameAdded);

    connect(ui->removeFrameButton, &QPushButton::clicked, this, &MainWindow::frameRemoved);
    connect(ui->removeFrameButton, &QPushButton::clicked, model, &Sprite::removeFrameRequested);

    connect(model, &Sprite::updateCurrentIndex, this, &MainWindow::canvasUpdate);
    connect(model, &Sprite::updateCurrentIndex, this, &MainWindow::updateCurrentFrameIndex);
    connect(model, &Sprite::updateTotalFrames, this, &MainWindow::updateTotalFrames);
    connect(model, &Sprite::updateFrames, this, &MainWindow::updateFrames);

    newTriggered();

    ui->menubar->raise();
}

MainWindow::~MainWindow()
{
    delete ui;
}

//Look into using the QFileDialog instead of a separate dialog box. AcceptMode of QFileDialog might allow you to save.
void MainWindow::saveTriggered()
{
    QString fileName = QFileDialog::getSaveFileName(
        this,
        "Save File",
        projectName,
        "Sprite Files (*.spp)"); //File Filter

    if(!fileName.isEmpty())
    {
        emit spriteSave(fileName);
    }
}

void MainWindow::loadTriggered()
{
    emit requestChangedStatus();
    if(changed)
    {
        saveTriggered();
    }
    changed = !changed;

    QFileDialog loadDialog(this);
    loadDialog.setFileMode(QFileDialog::ExistingFile);
    loadDialog.setNameFilter("Sprite Files (*.spp)");

    if(loadDialog.exec() == QDialog::Accepted)
    {
        QStringList selectedFiles = loadDialog.selectedFiles();
        if(!selectedFiles.isEmpty())
        {
            emit spriteLoad(selectedFiles[0]);
        }
    }

    loadAllFrames();
}

void MainWindow::newTriggered()
{
    emit requestChangedStatus();
    if(changed)
    {
        saveTriggered();
    }
    changed = !changed;
    int height;
    int width;
    QString newName;

    Dialog dialog(this);
    int result = dialog.exec();
    if(result == QDialog::Accepted)
    {
        height = dialog.getDimensions();
        width = dialog.getDimensions();
        newName = dialog.getName();
        if(!newName.isEmpty())
        {
            projectName = newName;
        }
        else
        {
            projectName = "untitled";
        }
        emit spriteNew(height, width);
    }
    else
    {
        height = dialog.getDimensions();
        width = dialog.getDimensions();
        newName = "untitled";
        emit spriteNew(height, width);
    }

    qDeleteAll(ui->containerWidget->findChildren<QLabel*>());
    ui->containerWidget->update();
}

void MainWindow::onEyedropperColorPicked(const QColor &pickedColor)
{
    lastColorLeft = pickedColor;
    onColorChanged(pickedColor, false, true);
}

void MainWindow::onColorChanged(const QColor &color, bool fromHistory, bool fromEyedropper)
{
    if (!color.isValid())
    {
        return;
    }

    // Only shift history if the color is not from a history button
    if(fromEyedropper)
    {
        lastColorLeft = color;
    }
    else if (!fromHistory && color != lastColorLeft)
    {
        lastColorRight = lastColorLeft;
        lastColorLeft = color;
    }

    // Update the style sheet for both buttons to refresh their background colors.
    ui->colorHistoryButton1->setStyleSheet(
        QString("QPushButton { background-color: %1; border: none; } "
                "QPushButton:checked { border: 2px solid yellow; }")
            .arg(lastColorLeft.name()));
    ui->colorHistoryButton2->setStyleSheet(
        QString("QPushButton { background-color: %1; border: none; } "
                "QPushButton:checked { border: 2px solid yellow; }")
            .arg(lastColorRight.name()));

    // Set the active color history button.
    ui->colorHistoryButton1->setChecked(true);
    ui->colorHistoryButton2->setChecked(false);

    // Emit the colorChanged signal with the active color.
    emit colorChanged(lastColorLeft);
}

void MainWindow::swapToLastColorLeft()
{
    // Set the first button as checked and the second as unchecked.
    ui->colorHistoryButton1->setChecked(true);
    ui->colorHistoryButton2->setChecked(false);

    // Emit the colorChanged signal with the first color.
    emit colorChanged(lastColorLeft);
}

void MainWindow::swapToLastColorRight()
{
    // Set the second button as checked and the first as unchecked.
    ui->colorHistoryButton2->setChecked(true);
    ui->colorHistoryButton1->setChecked(false);

    // Emit the colorChanged signal with the second color.
    emit colorChanged(lastColorRight);
}

void MainWindow::changedStatus(bool changed)
{
    this->changed = changed;
}

void MainWindow::handleOnionLayerInput(int numberOfLayers)
{
    QVector<QImage> beforeFrames;
    QVector<QImage> afterFrames;

    // get frames before
    for (int i = currentFrameIndex - numberOfLayers; i < currentFrameIndex; i++)
    {
        if (i >= 0 && i < spriteFrames.size())
        {
            beforeFrames.push_back((spriteFrames)[i]->getImage());
        }
    }

    // get frames after
    for (int i = currentFrameIndex + 1; i <= currentFrameIndex + numberOfLayers; i++)
    {
        if (i >= 0 && i < spriteFrames.size())
        {
            afterFrames.push_back((spriteFrames)[i]->getImage());
        }
    }

    ui->canvas->setOnionLayers(beforeFrames, afterFrames);
}

void MainWindow::loadAllFrames()
{
    // clear preview
    qDeleteAll(ui->containerWidget->findChildren<QLabel*>());
    QHBoxLayout *layout = qobject_cast<QHBoxLayout *>(ui->containerWidget->layout());

    if(!layout)
    {
        layout = new QHBoxLayout(ui->containerWidget);
        ui->containerWidget->setLayout(layout);
    }

    for(int index = 0; index < spriteFrames.size(); index++)
    {
        QImage image = spriteFrames.at(index)->getImage();

        if(!image.isNull())
        {
            QLabel *label = new QLabel(ui->containerWidget);
            label->setPixmap( QPixmap::fromImage(image));
            label->setScaledContents(true);
            layout->addWidget(label);
        }
    }

    ui->containerWidget->update();
    ui->scrollArea->update();
    ui->indexSelector->setMaximum(totalFramesInSprite);
}

void MainWindow::frameAdded()
{
    QHBoxLayout *layout = qobject_cast<QHBoxLayout *>(ui->containerWidget->layout());

    if(!layout)
    {
        layout = new QHBoxLayout(ui->containerWidget);
        ui->containerWidget->setLayout(layout);
    }

    layout->setSpacing(10);

    int previousFrame = currentFrameIndex - 1;

    Frame *frame = spriteFrames.at(previousFrame);

    if(ui->containerWidget->children().size() > currentFrameIndex)
    {
        QLayoutItem *item = layout->itemAt(previousFrame);
        QWidget *widget = item->widget();
        QLabel *label = qobject_cast<QLabel *>(widget);
        QImage image = frame->getImage();
        label->setPixmap(QPixmap::fromImage(image));
        label->setFixedSize(100, 100);
    }
    else
    {
        QImage image = frame->getImage();
        if(!image.isNull())
        {
            QLabel *label = new QLabel(ui->containerWidget);
            label->setPixmap( QPixmap::fromImage(image));
            label->setScaledContents(true);
            layout->addWidget(label);
        }
    }

    ui->containerWidget->update();
    ui->containerWidget->setMinimumWidth(100 * layout->count());
    ui->scrollArea->widget()->adjustSize();
    ui->scrollArea->update();
    ui->indexSelector->setMaximum(totalFramesInSprite);
}

void MainWindow::selectFrame(int index)
{
    int previousIndex = currentFrameIndex;

    emit updateFrameIndex(index - 1);

    QHBoxLayout *layout = qobject_cast<QHBoxLayout *>(ui->containerWidget->layout());

    int previousFrame = currentFrameIndex;

    if(currentFrameIndex >= previousIndex)
    {
        previousFrame = currentFrameIndex - 1;
    }

    Frame *frame = spriteFrames.at(previousFrame);

    if(ui->containerWidget->children().size() > currentFrameIndex)
    {
        QLayoutItem *item = layout->itemAt(previousFrame);
        QWidget *widget = item->widget();
        QLabel *label = qobject_cast<QLabel *>(widget);
        QImage image = frame->getImage();
        label->setPixmap(QPixmap::fromImage(image));
    }
    else
    {
        QImage image = frame->getImage();
        if(!image.isNull())
        {
            QLabel *label = new QLabel(ui->containerWidget);
            label->setPixmap( QPixmap::fromImage(image));
            label->setScaledContents(true);
            layout->addWidget(label);
        }
    }
}

void MainWindow::frameRemoved(int index)
{
    if (totalFramesInSprite == 0)
    {
        ui->canvas->clearCanvas();
        return;
    }

    // Get new valid frame index
    int newIndex = (index >= totalFramesInSprite) ? totalFramesInSprite - 1 : index;

    // Update UI Elements
    ui->canvas->clearCanvas();
    ui->canvas->setFrame(spriteFrames.at(newIndex));

    QHBoxLayout *layout = qobject_cast<QHBoxLayout *>(ui->containerWidget->layout());
    if (layout)
    {
        QLayoutItem *item = layout->takeAt(currentFrameIndex);
        if (item)
        {
            delete item->widget();  // Properly delete the UI element
            delete item;
        }
    }

    ui->containerWidget->update();

    if(totalFramesInSprite - 1 > 0)
    {
        ui->indexSelector->setMaximum(totalFramesInSprite - 1);
    }
    else
    {
        ui->indexSelector->setMaximum(1);
    }
}

void MainWindow::canvasUpdate(int currentIndex)
{
    ui->canvas->setFrame(spriteFrames.at(currentIndex));
    ui->canvas->update();
    handleOnionLayerInput(ui->onionLayerSpinBox->value());
}

void MainWindow::updateCurrentFrameIndex(int newIndex)
{
    currentFrameIndex = newIndex;
}

void MainWindow::updateTotalFrames(int totalFrames)
{
    totalFramesInSprite = totalFrames;
}

void MainWindow::updateFrames(vector<Frame*> frames)
{
    spriteFrames = frames;
}

