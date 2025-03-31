#include "canvas.h"
#include <QPainter>
#include <QMouseEvent>
#include <QDebug>
#include <Queue>


// Color when choosing eyedropper change the primary color to the eyedropper color
//

Canvas::Canvas(QWidget *parent)
    : QWidget(parent), currentFrame(nullptr), currentColor(Qt::black), currentTool(Pencil), pixelSize(1), drawing(false)//add back width and height
{
    image = QImage(400, 400, QImage::Format_ARGB32);// this and pixSize linked. find balance or sum.. width then height
    image.fill(Qt::transparent);

    // this->setFixedSize(image.width() * pixelWidth, image.height() * pixelHeight);//makes it look like your drawing the pixels... kinda
    this->setFixedSize(image.width() * pixelSize, image.height() * pixelSize);
    qDebug("here!");
}

void Canvas::setTool(Tool toolType) {
    currentTool = toolType;
    qDebug() << "Tool set to:" << toolType;
}


void Canvas::setColor(const QColor &color) {
    currentColor = color;
    update();
}

void Canvas::setPenSize(int size){
    penSize = size;
    qDebug() << size <<"pen now is";
}
//slot that listens for signal from sprite about frame.
void Canvas::setFrame(Frame *frame) {
    currentFrame = frame;

    if (currentFrame) {
        image = currentFrame -> getImage();
        pixelSize = 400 / image.height();
        // pixelWidth = 400 / image.width();
    }
    qDebug("currentFrame!");
    update();
}

QImage Canvas::getCurrentImage() const {
    return image.copy();
}

void Canvas::paintEvent(QPaintEvent *event) {
    QPainter painter(this);

    painter.fillRect(rect(), Qt::white);

    if (onionVisible) {
        qDebug("I made it to onion painting!");
        /*painter.setOpacity(0.3);*/ // semi-transparent

        for (int i = 0; i < onionLayersBefore.size(); ++i) {
            const QImage &layer = onionLayersBefore[i];

            for (int y = 0; y < layer.height(); ++y) {
                for (int x = 0; x < layer.width(); ++x) {
                    QColor color = layer.pixelColor(x, y);
                    if (color.alpha() > 0) {
                        //qDebug() << "Layer" << i << "non-transparent pixel at" << x << y << "with color" << color;
                        // painter.fillRect(x * pixelWidth, y * pixelHeight,
                        //                  pixelWidth, pixelHeight, color);
                        painter.fillRect(x * pixelSize, y * pixelSize,
                                         pixelSize, pixelSize, color);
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
                        // painter.fillRect(x * pixelWidth, y * pixelHeight,
                        //                  pixelWidth, pixelHeight, color);
                        painter.fillRect(x * pixelSize, y * pixelSize,
                                         pixelSize, pixelSize, color);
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
            //qDebug() << "afterrrrrrrrrrrrrrr";
            // QRect pixelRect(x * pixelWidth, y * pixelHeight, pixelWidth, pixelHeight);
            QRect pixelRect (x * pixelSize, y * pixelSize, pixelSize, pixelSize);
            painter.fillRect(pixelRect, color);
        }
    }

    // **Draw shape preview while dragging**
    if (drawing && (currentTool == Rectangle || currentTool == Circle)) {  // 3 = Rectangle, 2 = Circle
        QPen previewPen(Qt::red, 2, Qt::DashLine);  // Dashed red preview
        painter.setPen(previewPen);

        QRect shapeRect(startPoint, endPoint);

        if (currentTool == 2) {  // Rectangle Tool
            painter.drawRect(shapeRect);
        } else if (currentTool == 3) {  // Circle Tool
            painter.drawEllipse(shapeRect);
        }
    }
}


void Canvas::mousePressEvent(QMouseEvent *event) {
    drawing = true;
    QPoint currentPoint = event->position().toPoint();

    if (currentTool == Rectangle || currentTool == Circle) { // Circle or Rectangle
        startPoint = event->pos();
        endPoint = startPoint;
        update(); // Trigger repaint
    } else {
        drawAt(currentPoint);
    }
}


void Canvas::mouseMoveEvent(QMouseEvent *event) {// but maybe left and right wont matter
    if (drawing && (currentTool == Rectangle || currentTool == Circle)) {
        endPoint = event->pos();
        update(); // Redraw dynamically while dragging
    } else if (drawing) {
        QPoint currentPoint = event->position().toPoint();
        drawAt(currentPoint);
    }
}

void Canvas::mouseReleaseEvent(QMouseEvent *event) {
    if (drawing && (currentTool == Rectangle || currentTool == Circle)) {
        endPoint = event->pos();
        drawing = false;

        if (!currentFrame) {
            qDebug() << "currentFrame is null! Cannot draw!";
            return;
        }

        // Convert widget coordinates to image coordinates
        // int startX = startPoint.x() / pixelWidth;
        // int startY = startPoint.y() / pixelHeight;
        // int endX = endPoint.x() / pixelWidth;
        // int endY = endPoint.y() / pixelHeight;
        int startX = startPoint.x() / pixelSize;
        int startY = startPoint.y() / pixelSize;
        int endX = endPoint.x() / pixelSize;
        int endY = endPoint.y() / pixelSize;

        QRect rect(QPoint(startX, startY), QPoint(endX, endY));
        rect = rect.normalized(); // Ensure width/height are positive

        QPainter imagePainter(&image);
        imagePainter.setPen(QPen(currentColor, 1));

        if (currentTool == Rectangle) {  // Rectangle Tool
            imagePainter.drawRect(rect);
        } else if (currentTool == Circle) {  // Circle Tool
            imagePainter.drawEllipse(rect);
        }

        update(); // Refresh UI
    }

    drawing = false;
}


void Canvas::drawAt(QPoint position) {
    if (!currentFrame) {
        qDebug() << "currentFrame is null! sorry you cant draw yet";
        return;
    }

    qDebug() << "Tool at drawAt is:" << currentTool << "Expected:" << Pencil;
    qDebug() << penSize;

    int px = position.x() / pixelSize;
    int py = position.y() / pixelSize;
    qDebug() << penSize;
    QPainter painter(&image);
    QPen Brush(currentColor, 1);
    painter.setPen(Brush);

    qDebug() << (currentTool == Pencil);
    if (currentTool == Pencil) {  // Pencil Tool
    qDebug() << penSize;
        for (int dx = 0; dx < penSize; ++dx) {
            for (int dy = 0; dy < penSize; ++dy) {
                int drawX = px + dx;
                int drawY = py + dy;

                if (drawX >= 0 && drawX < image.width() && drawY >= 0 && drawY < image.height()) {
                    image.setPixelColor(drawX, drawY, currentColor);
                    currentFrame->drawAt(QPoint(drawX, drawY), currentColor);
                }
            }
        }
    }
    else if (currentTool == Eraser) {  // Eraser Tool

        for (int dx = 0; dx < penSize; ++dx) {
            for (int dy = 0; dy < penSize; ++dy) {
                int drawX = px + dx;
                int drawY = py + dy;

                if (drawX >= 0 && drawX < image.width() && drawY >= 0 && drawY < image.height()) {
                    image.setPixelColor(drawX, drawY, Qt::transparent);
                    currentFrame->drawAt(QPoint(drawX, drawY), Qt::transparent);
                }
            }
        }
    }
    else if (currentTool == Eyedropper) {  // Eyedropper
        QColor pickedColor = image.pixelColor(px, py);
        if (pickedColor.isValid()) {
            setColor(pickedColor);
            emit colorPicked(pickedColor);
        }
    }
    else if (currentTool == PaintBucket) {  // Paint Bucket (Flood Fill)
        QColor targetColor = image.pixelColor(px, py);
        if (targetColor != currentColor) {
            floodFill(px, py, targetColor, currentColor);
        }
    }
    //emit frameChanged();//notifies drawAt in the frame
    update();
}

void Canvas::floodFill(int x, int y, QColor oldColor, QColor newColor) {
    if (oldColor == newColor) return;  // Prevent infinite loop
    if (x < 0 || x >= image.width() || y < 0 || y >= image.height()) return;
    if (image.pixelColor(x, y) != oldColor) return;

    std::queue<QPoint> pixels;
    pixels.push(QPoint(x, y));

    while (!pixels.empty()) {
        QPoint p = pixels.front();
        pixels.pop();

        int px = p.x();
        int py = p.y();

        // Ensure we don't go outside image boundaries
        if (px < 0 || px >= image.width() || py < 0 || py >= image.height()) continue;

        QColor currentPixelColor = image.pixelColor(px,py);

        // Fill if the pixel is either old or transparent
        if(currentPixelColor != oldColor && currentPixelColor.alpha() != 0) continue;;

        // Set the new color
        image.setPixelColor(px, py, newColor);
        currentFrame->drawAt(QPoint(px, py), newColor);

        // Push neighboring pixels
        pixels.push(QPoint(px + 1, py));
        pixels.push(QPoint(px - 1, py));
        pixels.push(QPoint(px, py + 1));
        pixels.push(QPoint(px, py - 1));
    }

    update();
}



QImage Canvas::setOpacity(QImage& frame, double opacity)
{
    QImage newImg(frame.size(), QImage::Format_ARGB32);
    newImg.fill(Qt::transparent);

    for (int y = 0; y < frame.height(); ++y) {
        for (int x = 0; x < frame.width(); ++x) {
            QColor color = frame.pixelColor(x, y);
            if (color.alpha() > 0) {
                color.setAlphaF(color.alphaF() * opacity);  // Preserve transparency scaling
                newImg.setPixelColor(x, y, color);
            }
        }
    }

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
    //qDebug() << "number of before frames" << beforeFrames.size();

    double step = 0.8 / beforeFrames.size();
    double opacity = 0.1;

    for (QImage frame : beforeFrames) {
        if (frame.size() != image.size()) {
            frame = frame.scaled(image.size());
        }

        QImage newFrame = setOpacity(frame, opacity);
        onionLayersBefore.push_back(newFrame);
        opacity += step;
    }

    double afterStep = 0.8 / afterFrames.size();
    double afterOpacity = 0.1;
    for (int i = afterFrames.size() - 1; i >= 0; --i) {
        QImage frame = afterFrames[i];

        if (frame.size() != image.size()) {
            frame = frame.scaled(image.size());
        }

        QImage newFrame = setOpacity(frame, afterOpacity);
        onionLayersAfter.push_back(newFrame);
        afterOpacity += afterStep;
    }
}

//could be used in like a button or something. maybe it should be a slot?
void Canvas::toggleShowOnionLayer(bool showOn){
    onionVisible = showOn;
    update();
}


