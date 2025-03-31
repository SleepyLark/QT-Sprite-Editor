//Reviewed by Arnaud Cavalletto

#include "canvas.h"
#include "tool.h"
#include <QPainter>
#include <QMouseEvent>
#include <Queue>

Canvas::Canvas(QWidget *parent)
    : QWidget(parent), currentFrame(nullptr), currentColor(Qt::black), currentTool(Pencil), drawing(false), pixelSize(1)
{
    image = QImage(400, 400, QImage::Format_ARGB32);
    image.fill(Qt::transparent);

    this->setFixedSize(image.width() * pixelSize, image.height() * pixelSize);
}

void Canvas::setTool(Tool toolType)
{
    currentTool = toolType;
}

void Canvas::setColor(const QColor &color)
{
    currentColor = color;
    update();
}

void Canvas::setPenSize(int size)
{
    penSize = size;
}

void Canvas::setFrame(Frame *frame)
{
    currentFrame = frame;

    if (currentFrame) {
        image = currentFrame -> getImage();
        pixelSize = (400 + image.height() - 1) / image.height();
    }
    update();
}

QImage Canvas::getCurrentImage() const
{
    return image.copy();
}

void Canvas::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);

    QColor color1(240,240,240);
    QColor color2(200,200,200);

    for (int y = 0; y < height(); y += pixelSize)
    {
        for (int x = 0; x < width(); x += pixelSize)
        {
            bool pixelPosition = (x / pixelSize) + (y / pixelSize);
            bool isEven = pixelPosition % 2 == 0;
            if(isEven)
            {
                painter.fillRect(x, y, pixelSize, pixelSize, color1);
            }else
            {
                painter.fillRect(x, y, pixelSize, pixelSize, color2);
            }
        }
    }

    if (onionVisible) {
        for (int i = 0; i < onionLayersBefore.size(); i++)
        {
            const QImage &layer = onionLayersBefore[i];

            for (int y = 0; y < layer.height(); y++)
            {
                for (int x = 0; x < layer.width(); x++)
                {
                    QColor color = layer.pixelColor(x, y);
                    if (color.alpha() > 0)
                    {
                        painter.fillRect(x * pixelSize, y * pixelSize,
                                         pixelSize, pixelSize, color);
                    }
                }
            }
        }

        for (int i = 0; i < onionLayersAfter.size(); i++)
        {
            const QImage &layer = onionLayersAfter[i];

            for (int y = 0; y < layer.height(); y++)
            {
                for (int x = 0; x < layer.width(); x++)
                {
                    QColor color = layer.pixelColor(x, y);
                    if (color.alpha() > 0)
                    {
                        painter.fillRect(x * pixelSize, y * pixelSize,
                                         pixelSize, pixelSize, color);
                    }
                }
            }
        }
    }

    for (int y = 0; y < image.height(); y++)
    {
        for (int x = 0; x < image.width(); x++)
        {
            QColor color = image.pixelColor(x, y);
            QRect pixelRect (x * pixelSize, y * pixelSize, pixelSize, pixelSize);
            painter.fillRect(pixelRect, color);
        }
    }

    // **Draw shape preview while dragging**
    if (drawing && (currentTool == Rectangle || currentTool == Circle))
    {
        QPen previewPen(Qt::red, 2, Qt::DashLine);
        painter.setPen(previewPen);

        QRect shapeRect(startPoint, endPoint);

        if (currentTool == 2)
        {
            painter.drawRect(shapeRect);
        }else if (currentTool == 3)
        {
            painter.drawEllipse(shapeRect);
        }
    }
}

void Canvas::mousePressEvent(QMouseEvent *event)
{
    drawing = true;
    QPoint currentPoint = event->position().toPoint();

    if (currentTool == Rectangle || currentTool == Circle)
    {
        startPoint = event->pos();
        endPoint = startPoint;
        update();
    }else
    {
        drawAt(currentPoint);
    }
}

void Canvas::mouseMoveEvent(QMouseEvent *event)
{
    if (drawing && (currentTool == Rectangle || currentTool == Circle))
    {
        endPoint = event->pos();
        update();
    } else if (drawing)
    {
        QPoint currentPoint = event->position().toPoint();
        drawAt(currentPoint);
    }
}

void Canvas::mouseReleaseEvent(QMouseEvent *event)
{
    if (drawing && (currentTool == Rectangle || currentTool == Circle))
    {
        endPoint = event->pos();
        drawing = false;

        if (!currentFrame)
        {
            return;
        }

        int startX = startPoint.x() / pixelSize;
        int startY = startPoint.y() / pixelSize;
        int endX = endPoint.x() / pixelSize;
        int endY = endPoint.y() / pixelSize;

        QRect rect(QPoint(startX, startY), QPoint(endX, endY));
        rect = rect.normalized();

        QPainter imagePainter(&image);
        imagePainter.setPen(QPen(currentColor, 1));

        if (currentTool == Rectangle)
        {
            imagePainter.drawRect(rect);
        } else if (currentTool == Circle)
        {
            imagePainter.drawEllipse(rect);
        }
        currentFrame->setImage(image);
        update();
    }

    drawing = false;
}

void Canvas::drawAt(QPoint position)
    {
    if (!currentFrame) {
        return;
    }

    int px = position.x() / pixelSize;
    int py = position.y() / pixelSize;

    QPainter painter(&image);
    QPen Brush(currentColor, 1);
    painter.setPen(Brush);

    if (currentTool == Pencil)
    {
        for (int dx = 0; dx < penSize; dx++)
        {
            for (int dy = 0; dy < penSize; dy++)
            {
                int drawX = px + dx;
                int drawY = py + dy;

                if (drawX >= 0 && drawX < image.width() && drawY >= 0 && drawY < image.height())
                {
                    image.setPixelColor(drawX, drawY, currentColor);
                    currentFrame->drawAt(QPoint(drawX, drawY), currentColor);
                }
            }
        }
    }
    else if (currentTool == Eraser)
    {
        for (int dx = 0; dx < penSize; dx++)
        {
            for (int dy = 0; dy < penSize; dy++)
            {
                int drawX = px + dx;
                int drawY = py + dy;

                if (drawX >= 0 && drawX < image.width() && drawY >= 0 && drawY < image.height())
                {
                    image.setPixelColor(drawX, drawY, Qt::transparent);
                    currentFrame->drawAt(QPoint(drawX, drawY), Qt::transparent);
                }
            }
        }
    }
    else if (currentTool == Eyedropper)
    {
        QColor pickedColor = image.pixelColor(px, py);
        if (pickedColor.isValid())
        {
            if(pickedColor.alpha() != 000)
            {
                setColor(pickedColor);
                emit colorPicked(pickedColor);
            }
        }
    }
    else if (currentTool == PaintBucket)
    {
        QColor targetColor = image.pixelColor(px, py);
        if (targetColor != currentColor)
        {
            floodFill(px, py, targetColor, currentColor);
        }
    }
    update();
}

void Canvas::floodFill(int x, int y, QColor oldColor, QColor newColor)
{
    // Prevents infinite loop
    if (oldColor == newColor) { return ;}
    if (x < 0 || x >= image.width() || y < 0 || y >= image.height()) { return; }
    if (image.pixelColor(x, y) != oldColor) { return; }

    std::queue<QPoint> pixels;
    pixels.push(QPoint(x, y));

    while (!pixels.empty())
    {
        QPoint p = pixels.front();
        pixels.pop();

        int px = p.x();
        int py = p.y();

        // Ensure we don't go outside image boundaries
        if (px < 0 || px >= image.width() || py < 0 || py >= image.height()) { continue; }

        QColor currentPixelColor = image.pixelColor(px,py);

        // Fill if the pixel is either old or transparent
        if(currentPixelColor != oldColor && currentPixelColor.alpha() != 0) { continue; }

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

QImage Canvas::setTransparency(QImage& frame, double opacity)
{
    QImage newImg(frame.size(), QImage::Format_ARGB32);
    newImg.fill(Qt::transparent);

    for (int y = 0; y < frame.height(); y++)
    {
        for (int x = 0; x < frame.width(); x++)
        {
            QColor color = frame.pixelColor(x, y);
            if (color.alpha() > 0)
            {
                color.setAlphaF(color.alphaF() * opacity);  // Preserve transparency scaling
                newImg.setPixelColor(x, y, color);
            }
        }
    }

    return newImg;
}

void Canvas::setOnionLayers(QVector<QImage> beforeFrames, QVector<QImage> afterFrames)
{
    onionLayersBefore.clear();
    onionLayersAfter.clear();

    double step = 0.8 / beforeFrames.size();
    double opacity = 0.1;

    for (QImage frame : beforeFrames)
    {
        if (frame.size() != image.size())
        {
            frame = frame.scaled(image.size());
        }

        QImage newFrame = setTransparency(frame, opacity);
        onionLayersBefore.push_back(newFrame);
        opacity += step;
    }

    double afterStep = 0.8 / afterFrames.size();
    double afterOpacity = 0.1;
    for (int i = afterFrames.size() - 1; i >= 0; --i)
    {
        QImage frame = afterFrames[i];

        if (frame.size() != image.size())
        {
            frame = frame.scaled(image.size());
        }

        QImage newFrame = setTransparency(frame, afterOpacity);
        onionLayersAfter.push_back(newFrame);
        afterOpacity += afterStep;
    }

    update();
}

void Canvas::toggleShowOnionLayer(bool showOn)
{
    onionVisible = showOn;
    update();
}

void Canvas::clearCanvas()
{
    image.fill(Qt::transparent);
    update();
}


