#include "drawingtoolbar.h"
#include <QAction>
#include <QPushButton>

DrawingToolBar::DrawingToolBar(QWidget *parent)
    : QToolBar(parent)
{
    // Create and configure brush tool
    brushAction = new QAction("Brush", this);
    connect(brushAction, &QAction::triggered, this, &DrawingToolBar::selectBrush);
    addAction(brushAction);

    // Create and configure eraser tool
    eraserAction = new QAction("Eraser", this);
    connect(eraserAction, &QAction::triggered, this, &DrawingToolBar::selectEraser);
    addAction(eraserAction);

    // Create and configure paint bucket tool
    colorBucketAction = new QAction("Paint Bucket", this);
    connect(colorBucketAction, &QAction::triggered, this, &DrawingToolBar::selectColorBucket);
    addAction(colorBucketAction);

    // Create and configure color picker (eyedropper) tool
    colorPickerAction = new QAction("Color Picker", this);
    connect(colorPickerAction, &QAction::triggered, this, &DrawingToolBar::selectColorPicker);
    addAction(colorPickerAction);

    // Create and configure rectangle shape tool
    rectangleAction = new QAction("Rectangle", this);
    connect(rectangleAction, &QAction::triggered, this, &DrawingToolBar::selectRectangle);
    addAction(rectangleAction);

    // Create and configure circle shape tool
    circleAction = new QAction("Circle", this);
    connect(circleAction, &QAction::triggered, this, &DrawingToolBar::selectCircle);
    addAction(circleAction);
}

void DrawingToolBar::selectBrush()
{
    emit toolSelected(ToolType::Brush);
}

void DrawingToolBar::selectEraser()
{
    emit toolSelected(ToolType::Eraser);
}

void DrawingToolBar::selectColorBucket()
{
    emit toolSelected(ToolType::ColorBucket);
}

void DrawingToolBar::selectColorPicker()
{
    emit colorPicked();
}

void DrawingToolBar::selectRectangle()
{
    emit toolSelected(ToolType::Rectangle);
}

void DrawingToolBar::selectCircle()
{
    emit toolSelected(ToolType::Circle);
}
