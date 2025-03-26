#include "drawingtoolbar.h"
#include <QAction>
#include <QToolBar>

DrawingToolBar::DrawingToolBar(QWidget *parent)
    : QToolBar(parent)
{
    // Create actions with text labels instead of icons
    brushAction = new QAction("Brush", this);
    eraserAction = new QAction("Eraser", this);
    colorBucketAction = new QAction("Paint Bucket", this);
    colorPickerAction = new QAction("Eyedropper", this);

    // Connect actions to respective slots
    connect(brushAction, &QAction::triggered, this, &DrawingToolBar::selectBrush);
    connect(eraserAction, &QAction::triggered, this, &DrawingToolBar::selectEraser);
    connect(colorBucketAction, &QAction::triggered, this, &DrawingToolBar::selectColorBucket);
    connect(colorPickerAction, &QAction::triggered, this, &DrawingToolBar::selectColorPicker);

    // Add actions to the toolbar
    addAction(brushAction);
    addAction(eraserAction);
    addAction(colorBucketAction);
    addAction(colorPickerAction);
}

void DrawingToolBar::selectBrush()
{
    emit toolSelected(0); // Brush tool selected
}

void DrawingToolBar::selectEraser()
{
    emit toolSelected(1); // Eraser tool selected
}

void DrawingToolBar::selectColorBucket()
{
    emit toolSelected(2); // Paint Bucket tool selected
}

void DrawingToolBar::selectColorPicker()
{
    emit colorPicked(); // Eyedropper tool activated
}
