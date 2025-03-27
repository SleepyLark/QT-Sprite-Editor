#include "canvas.h"
#include <QPainter>
#include <QMouseEvent>

Canvas::Canvas(QWidget *parent)
    : QWidget(parent), currentFrame(nullptr), currentColor(Qt::black), currentTool(0), pixelSize(15), drawing(false)
{
    image = QImage(32, 28, QImage::Format_ARGB32);// this and pixSize linked. find balance or sum.. width then height
    image.fill(Qt::white);

    this->setFixedSize(image.width() * pixelSize, image.height() * pixelSize);//makes it look like your drawing the pixels... kinda
}

/*
 * moved to frame to better isolate view from model.
 *
void Canvas::setTool(int toolType) {//easy
    currentTool = toolType;
}

void Canvas::setColor(const QColor &color) {//easy
    currentColor = color;
}

*/

//slot that listens for signal from sprite about frame.
void Canvas::setFrame(Frame *frame) {//easy
    currentFrame = frame;
    update();
}

QImage Canvas::getCurrentImage() const {//easy
    return image.copy(); // maybe ref??
}

void Canvas::paintEvent(QPaintEvent *event) {
    QPainter painter(this);

    for (int y = 0; y < image.height(); y++) {
        for (int x = 0; x < image.width(); x++) {
            QColor color = image.pixelColor(x, y);

            QRect pixelRect(x * pixelSize, y * pixelSize, pixelSize, pixelSize);
            painter.fillRect(pixelRect, color);

            //painter.drawRect(pixelRect);
        }
    }
}

void Canvas::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::RightButton) {
        currentTool = 1;
    }
    drawing = true;
    QPoint currentPoint = event->position().toPoint();
    drawAt(currentPoint);
}


void Canvas::mouseMoveEvent(QMouseEvent *event) {// but maybe left and right wont matter
    if (drawing){
        if ((event->buttons() & Qt::RightButton) && drawing) {
            currentTool = 1;
        }

        QPoint currentPoint = event->position().toPoint();
        drawAt(currentPoint);
        // QPainter painter(&image);// doesnt work but could
        // QPen pen(Qt::black, 1);
        // painter.setPen(pen);
        // painter.drawLine(lastPoint, currentPoint);
        // lastPoint = currentPoint;
        // update();
    }
}

void Canvas::mouseReleaseEvent(QMouseEvent *event) {//stops drawing
    drawing = false;

}

//
void Canvas::drawAt(QPoint position) {//draw
    int px = position.x() / pixelSize;
    int py = position.y() / pixelSize;

    QPainter painter(&image);
    QPen Brush(currentColor, 1);//we could send in white then the ifelse would go bye bye
    painter.setPen(Brush);

    if (currentTool == 0) {///handles erasing here
        painter.drawPoint(px, py);
    } else if (currentTool == 1) {
        painter.setPen(QPen(Qt::white));
        painter.drawPoint(px, py);
    }

    //emit frameChanged();
    update();
}
*/
