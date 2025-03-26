#ifndef CANVAS_H
#define CANVAS_H
#include <QWidget>
#include <QColor>
#include <QMouseEvent>
#include "frame.h"

class Canvas: public QWidget
{
    Q_OBJECT

public:
    Canvas(QWidget *parent = nullptr);

    void setTool(int toolType);
    void setColor(const QColor &color);
    void setFrame(Frame *frame);

    void paintEvent(QPaintEvent *event);
    void mousePressEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);
    QImage getCurrentImage() const;//for frame

private:
    Frame *currentFrame;
    QColor currentColor;
    int currentTool;
    int pixelSize;
    bool drawing;
    // QPoint lastPoint;//maybe not needed
    QImage image;

    void drawAt(QPoint position);

// signals:
    // void frameChanged();
};

#endif // CANVAS_H
