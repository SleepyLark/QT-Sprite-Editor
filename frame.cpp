#include "frame.h"
#include "json.h"
#include <vector>
#include <QColor>
#include <QRect>
#include <QPoint>
#include <QPainter>
#include <QMouseEvent>
#include <QDebug>

/**
 * @file frame.cpp
 * @brief Implementation for the Frame class.
 *
 * This file implements the methods for managing pixel data in a sprite frame,
 * including drawing, JSON serialization/deserialization, and input validation.
 * The implementation adheres to high coding standards without changing the core logic.
 */

using json = nlohmann::json;

/**
 * @brief Default constructor.
 *
 * Initializes the frame with a 32x32 QImage, fills it with white,
 * and sets default values for internal state.
 */
Frame::Frame()
    : hasChanged(false),
    imageData(32, 32, QImage::Format_ARGB32),
    currentTool(0),
    pixelSize(1),
    isDrawing(false)
{
    imageData.fill(Qt::white);
}

/**
 * @brief Constructs a Frame with specified dimensions.
 * @param width The width of the frame.
 * @param height The height of the frame.
 *
 * Initializes the frame with a QImage of the given dimensions and fills it with white.
 */
{
    //defaults the flag to false to indicate no changes have been made.
    frameHasChanged = false;

    /* Creates a Qimage for pixel manipulation. I have arbitrarily decided to use 32 x 32 as that is a classic pixel size,
    * but we can change it or possible allow the user to edit the numnber of pixels at a later date.
    */
    imageData = new QImage( 32, 32, QImage::Format_ARGB32);
}

Frame::Frame(int width, int height)
    : hasChanged(false),
    imageData(width, height, QImage::Format_ARGB32),
    currentTool(0),
    pixelSize(1),
    isDrawing(false)
{
    imageData.fill(Qt::white);
    frameHasChanged = false;
    imageData = new QImage(width, height, QImage::Format_ARGB32);
}

Frame::Frame(const Frame &other)
{
    frameHasChanged = other.frameHasChanged;
    imageData = new QImage(*other.imageData);
}

Frame &Frame::operator=(Frame other)
{
    std::swap(frameHasChanged,other.frameHasChanged);
    std::swap(imageData,other.imageData);
    return *this;
}

Frame::~Frame()
{
    delete imageData;
}

/**
 * @brief Sets the active drawing tool.
 * @param toolType Integer representing the drawing tool (e.g., 0 = brush, 1 = eraser).
 */
void Frame::setTool(int toolType)
{
    currentTool = toolType;
}

/**
 * @brief Retrieves the current image data.
 * @return QImage copy of the frame's image.
 */
QImage Frame::getImage()
{
    return *imageData;
}

/**
 * @brief Serializes the Frame object into a JSON structure.
 * @param jsonData JSON object to populate.
 * @param frame The Frame object to serialize.
 *
 * The function saves the image dimensions and pixel RGBA values.
 *
 */
void to_json(json& jsonData, const Frame& frame)
{
    jsonData = json();
    jsonData["width"] = frame.imageData.width();
    jsonData["height"] = frame.imageData.height();
    //width
    jsonData["width"] = frame.imageData->width();
    //height
    jsonData["height"] = frame.imageData->width();
    // QImage data that holds RGBA values.
    jsonData["colors"] = json::array();
    for (int row = 0; row < frame.imageData.height(); ++row)
    for (int row = 0; row < frame.imageData->height(); row++)
    {
        json rowPixels = json::array();
        for (int column = 0; column < frame.imageData.width(); ++column)
        for (int column=0; column < frame.imageData->width(); column++)
        {
            QPoint currentPixel(column, row);
            QColor currentColor = frame.imageData.pixelColor(currentPixel);
            rowPixels.push_back({ currentColor.red(), currentColor.green(), currentColor.blue(), currentColor.alpha() });
            QPoint currentPixel(row,column);
            QColor currentColor = frame.imageData->pixelColor(currentPixel);
            rowPixels.push_back({currentColor.red(), currentColor.green(), currentColor.blue(), currentColor.alpha()});
        }
        jsonData["colors"].push_back(rowPixels);
    }
}

/**
 * @brief Deserializes a Frame object from a JSON structure.
 * @param jsonData JSON object containing frame data.
 * @param frame The Frame object to be populated.
 *
 * Reconstructs the QImage from stored dimensions and RGBA values.
 */
void from_json(const json& jsonData, Frame& frame)
{
    int imageWidth = jsonData.at("width").get<int>();
    int imageHeight = jsonData.at("height").get<int>();

    frame.imageData = QImage(imageWidth, imageHeight, QImage::Format_ARGB32);
    if (frame.imageData.isNull()) {
        qWarning() << "from_json: Failed to create QImage with dimensions" << imageWidth << "x" << imageHeight;
        return;
    }
    //retrieve the Qimage
    frame.imageData = new QImage(imageWidth, imageHeight, QImage::Format_ARGB32);

    const json& pixelData = jsonData.at("colors");
    for (int row = 0; row < frame.imageData.height(); ++row)
    for (int row = 0; row < frame.imageData->height(); row++)
    {
        const json& rowPixels = pixelData.at(row);
        for (int column = 0; column < frame.imageData.width(); ++column)
        for (int columns=0; columns < frame.imageData->width(); columns++)
        {
            std::vector<int> rgbData = rowPixels.at(column).get<std::vector<int>>();
            if (rgbData.size() >= 4)
            {
                QColor pixelColor(rgbData[0], rgbData[1], rgbData[2], rgbData[3]);
                frame.imageData.setPixelColor(column, row, pixelColor);
            }
            else {
                qWarning() << "from_json: Insufficient RGBA data at row" << row << "column" << column;
                //Create QColor from values
                QColor pixelColor(rgbData[0], rgbData[1],rgbData[2], rgbData[3]);
                //set pixels
                frame.imageData->setPixelColor(columns,row,pixelColor);
            }
        }
    }
}

/**
 * @brief Draws a pixel at the given widget position.
 * @param position The widget coordinate where drawing is requested.
 * @param color The QColor to be drawn.
 *
 * Converts widget coordinates to image pixel coordinates using pixelSize,
 * performs boundary checking, and updates the pixel in imageData.
 */
void Frame::drawAt(QPoint position, QColor color)
{
    // Convert coordinates to image pixel.
    int pixelX = position.x() / pixelSize;
    int pixelY = position.y() / pixelSize;

    // Boundary check: Ensure the computed pixel position is valid.
    if (!imageData.rect().contains(pixelX, pixelY))
    {
        qWarning() << "drawAt: Computed coordinates (" << pixelX << "," << pixelY << ") are out of bounds.";
        return;
    }

    // Create a painter to update the image.
    QPainter painter(&imageData);
    QPen pen(color, 1);
    painter.setPen(pen);
    //Create Qcolor for colors, get brush
    QPainter painter(imageData);
    QPen Brush(pixelColor, 1);
    painter.setPen(Brush);

    // Update the pixel color.
    imageData.setPixelColor(pixelX, pixelY, color);
    //sets color
    imageData->setPixelColor(px, py, pixelColor);

    // Mark the frame as changed.
    hasChanged = true;
}
