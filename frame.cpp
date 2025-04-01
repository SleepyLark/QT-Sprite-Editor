#include "frame.h"
#include "json.h"
#include "qpainter.h"
#include <vector>
#include <QColor>
#include <QPoint>
#include <qDebug>


// Alias for convenience.
using json = nlohmann::json;

// * Code reviewed by Skyler Fitzgerald

Frame::Frame()
    : frameHasChanged(false),
    imageData(new QImage(32, 32, QImage::Format_ARGB32))
{
    imageData->fill(Qt::transparent);
}

Frame::Frame(int width, int height)
    : frameHasChanged(false),
    imageData(new QImage(width, height, QImage::Format_ARGB32))
{
    imageData->fill(Qt::transparent);
}

Frame::Frame(const Frame &other)
    : frameHasChanged(other.frameHasChanged),
    imageData(new QImage(*other.imageData))
{}

Frame &Frame::operator=(Frame other)
{
    // Implements the copy-and-swap idiom for robust assignment.
    std::swap(frameHasChanged, other.frameHasChanged);
    std::swap(imageData, other.imageData);
    return *this;
}

Frame::~Frame()
{
    delete imageData;
}

QImage Frame::getImage()
{
    return *imageData; // Return a copy to prevent accidental modifications.
}

void Frame::setImage(const QImage &newImage)
{
    *imageData = newImage;
    frameHasChanged = true;
}

// ====[JSON Serialization/Deserialization]====

void to_json(json& jsonData, const Frame& frame)
{
    jsonData = json(); // Start with an empty JSON object.
    jsonData["width"] = frame.imageData->width();
    jsonData["height"] = frame.imageData->height();
    jsonData["colors"] = json::array();

    // Serialize pixel data row-by-row.
    for (int row = 0; row < frame.imageData->height(); row++)
    {
        json rowPixels = json::array();
        for (int col = 0; col < frame.imageData->width(); col++)
        {
            // Note: QImage uses (col, row) coordinates.
            QPoint currentPixel(col, row);
            QColor currentColor = frame.imageData->pixelColor(currentPixel);
            rowPixels.push_back({ currentColor.red(), currentColor.green(), currentColor.blue(), currentColor.alpha() });
        }
        jsonData["colors"].push_back(rowPixels);
    }
}

void from_json(const json& jsonData, Frame& frame)
{
    int imageWidth = jsonData.at("width").get<int>();
    int imageHeight = jsonData.at("height").get<int>();

    // Clean up existing imageData if present.
    if (frame.imageData)
    {
        delete frame.imageData;
    }
    frame.imageData = new QImage(imageWidth, imageHeight, QImage::Format_ARGB32);
    frame.imageData->fill(Qt::transparent);

    // Deserialize pixel data.
    const json& pixelData = jsonData.at("colors");
    for (int row = 0; row < imageHeight; row++)
    {
        const json& rowPixels = pixelData.at(row);
        for (int col = 0; col < imageWidth; col++)
        {
            std::vector<int> rgbaValues = rowPixels.at(col).get<std::vector<int>>();
            if (rgbaValues.size() >= 4)
            {
                QColor pixelColor(rgbaValues[0], rgbaValues[1], rgbaValues[2], rgbaValues[3]);
                frame.imageData->setPixelColor(col, row, pixelColor);
            }
            else
            {
                qWarning() << "Invalid RGBA data at (" << col << "," << row << ").";
            }
        }
    }
}

void Frame::drawAt(QPoint position, QColor pixelColor)
{
    // Convert widget coordinates to image pixel coordinates.
    int pixelX = position.x();
    int pixelY = position.y();

    // Draw the pixel.
    QPainter painter(imageData);
    QPen pen(pixelColor, 1);
    painter.setPen(pen);
    imageData->setPixelColor(pixelX, pixelY, pixelColor);

    // Mark the frame as modified.
    frameHasChanged = true;
}
