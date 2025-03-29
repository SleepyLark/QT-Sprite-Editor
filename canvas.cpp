#include "canvas.h"
#include <QPainter>
#include <QMouseEvent>
#include <QDebug>


Canvas::Canvas(QWidget *parent)
    : QWidget(parent), currentFrame(nullptr), currentColor(Qt::black), currentTool(0), pixelWidth(1), pixelHeight(1), drawing(false)
{
    image = QImage(400, 400, QImage::Format_ARGB32);// this and pixSize linked. find balance or sum.. width then height

    this->setFixedSize(image.width() * pixelWidth, image.height() * pixelHeight);//makes it look like your drawing the pixels... kinda
    qDebug("here!");
}

void Canvas::setTool(int toolType) {
    currentTool = toolType;
}

void Canvas::setColor(const QColor &color) {
    currentColor = color;
}

//slot that listens for signal from sprite about frame.
void Canvas::setFrame(Frame *frame) {
    currentFrame = frame;

    if (currentFrame) {
        image = currentFrame -> getImage().scaled(400, 400, Qt::AspectRatioMode(Qt::KeepAspectRatio), Qt::TransformationMode(Qt::SmoothTransformation));
        image.fill(Qt::white);
        QImage frameImage = currentFrame ->getImage();
        pixelHeight = 400 / frameImage.height();
        pixelWidth = 400 / frameImage.width();
    }
    qDebug("currentFrame!");
    update();
}

QImage Canvas::getCurrentImage() const {//easy
    return image.copy(); // maybe ref??
}

void Canvas::paintEvent(QPaintEvent *event) {
    QPainter painter(this);

    if (onionVisible) {
        qDebug("I made it to paintEvent!");
        /*painter.setOpacity(0.3);*/ // semi-transparent

        for (int i = 0; i < onionLayersBefore.size(); ++i) {
            const QImage &layer = onionLayersBefore[i];

            for (int y = 0; y < layer.height(); ++y) {
                for (int x = 0; x < layer.width(); ++x) {
                    QColor color = layer.pixelColor(x, y);
                    if (color.alpha() > 0) {
                        painter.fillRect(x * pixelWidth, y * pixelHeight,
                                         pixelWidth, pixelHeight, color);
                    }
                }
            }
        }

        for (int i = 0; i < onionLayersAfter.size(); ++i) {
            const QImage &layer = onionLayersAfter[i];

            for (int y = 0; y < layer.height(); ++y) {
                for (int x = 0; x < layer.width(); ++x) {
                    QColor color = layer.pixelColor(x, y);
                    if (color.alpha() > 0) {
                        painter.fillRect(x * pixelWidth, y * pixelHeight,
                                         pixelWidth, pixelHeight, color);
                    }
                }
            }
        }
        // painter.setOpacity(1.0); // restore full opacity
    }

    // regular frame
    for (int y = 0; y < image.height(); y++) {
        for (int x = 0; x < image.width(); x++) {
            QColor color = image.pixelColor(x, y);

            QRect pixelRect(x * pixelWidth, y * pixelHeight, pixelWidth, pixelHeight);
            painter.fillRect(pixelRect, color);
        }
    }
}


void Canvas::mousePressEvent(QMouseEvent *event) {
    drawing = true;
    QPoint currentPoint = event->position().toPoint();
    drawAt(currentPoint);
    qDebug("MousePress!");
}


void Canvas::mouseMoveEvent(QMouseEvent *event) {// but maybe left and right wont matter
    if (drawing){
        QPoint currentPoint = event->position().toPoint();
        drawAt(currentPoint);
        qDebug("MouseMove!");
    }
}

void Canvas::mouseReleaseEvent(QMouseEvent *event) {//stops drawing
    drawing = false;

}

void Canvas::drawAt(QPoint position) {
    if (!currentFrame) {
        qDebug() << "currentFrame is null! sorry you cant draw yet";
        return;
    }

    int px = position.x() / pixelWidth;
    int py = position.y() / pixelHeight;

    QPainter painter(&image);
    QPen Brush(currentColor, 1);
    painter.setPen(Brush);

    if (currentTool == 0) {///handles erasing here
        painter.setCompositionMode(QPainter::CompositionMode_SourceOver);
        painter.drawPoint(px, py);
        currentFrame->drawAt(position, currentColor);
    } else if (currentTool == 1) {
        painter.setCompositionMode(QPainter::CompositionMode_Source);
        QPen eraser(Qt::transparent,1);
        painter.setPen(eraser);
        painter.drawPoint(px, py);

        currentFrame->drawAt(position, Qt::transparent);
    }

    //emit frameChanged();//notifies drawAt in the frame
    update();
}


QImage Canvas::setOpacity(QImage& frame, double opacity)
{
    QImage newImg(frame.size(), QImage::Format_ARGB32);
    newImg.fill(Qt::transparent);

    QPainter painter(&newImg);
    painter.setOpacity(opacity);
    painter.drawImage(QRect(0, 0, frame.width(), frame.height()), frame);

    return newImg;
}


/**
     * @brief setONionLayers: Sets the onion skin layers to be displayed.
     * Accepts a list of QImages that will be rendered with
     * reduced opacity behind the current frame.
     * @param frames: A QVector of QImage objects representing onion layers.
     */
void Canvas::setOnionLayers(QVector<QImage> beforeFrames, QVector<QImage> afterFrames){
    onionLayersBefore.clear();
    onionLayersAfter.clear();
    double opacity = 0.1;
    for (QImage frame : beforeFrames) {
        QImage newFrame;
        opacity += .8/beforeFrames.size();
        newFrame = setOpacity(frame, opacity);
        onionLayersBefore.push_back(newFrame);
    }

    opacity = 0.0;
    for (QImage frame : afterFrames) {
        QImage newFrame;
        opacity += 0.5;
        newFrame = setOpacity(frame, opacity);
        onionLayersAfter.push_back(newFrame);
    }
}

//could be used in like a button or something. maybe it should be a slot?
void Canvas::toggleShowOnionLayer(){
    onionVisible = !onionVisible;
    update();
}


