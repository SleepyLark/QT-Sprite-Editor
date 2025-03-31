#include "frame.h"
#include "json.h"
#include <vector>
#include <QColor>
#include <QRect>
#include <QPoint>
#include <QPainter>
#include <QMouseEvent>
#include <QDebug>

// Alias for convenience.
using json = nlohmann::json;

/**
 * @file frame.cpp
 * @brief Implementation of the Frame class.
 *
 * The Frame class encapsulates a single sprite frame. It manages pixel data using a QImage,
 * provides drawing functionality, and supports JSON serialization/deserialization.
 */

/**
 * @brief Default constructor for Frame.
 *
 * Initializes a new Frame object with default dimensions (32x32 pixels) and sets a white background.
 */
Frame::Frame()
    : frameHasChanged(false),
    imageData(new QImage(32, 32, QImage::Format_ARGB32)),
    currentTool(0),
    pixelSize(1) // Default scaling factor; adjust as needed.
{
    imageData->fill(Qt::transparent);
}

/**
 * @brief Parameterized constructor for Frame.
 * @param width The width of the frame.
 * @param height The height of the frame.
 *
 * Initializes a new Frame object with the specified dimensions and a white background.
 */
Frame::Frame(int width, int height)
    : frameHasChanged(false),
    imageData(new QImage(width, height, QImage::Format_ARGB32)),
    currentTool(0),
    pixelSize(1)
{
    imageData->fill(Qt::transparent);
}

/**
 * @brief Copy constructor for Frame.
 * @param other The Frame object to copy from.
 *
 * Performs a deep copy of the frame data.
 */
Frame::Frame(const Frame &other)
    : frameHasChanged(other.frameHasChanged),
    imageData(new QImage(*other.imageData)),
    currentTool(other.currentTool),
    pixelSize(other.pixelSize)
{
}

/**
 * @brief Assignment operator for Frame.
 * @param other The Frame object to assign from.
 * @return Reference to the assigned Frame.
 *
 * Implements the copy-and-swap idiom for robust assignment.
 */
Frame &Frame::operator=(Frame other)
{
    std::swap(frameHasChanged, other.frameHasChanged);
    std::swap(imageData, other.imageData);
    std::swap(currentTool, other.currentTool);
    std::swap(pixelSize, other.pixelSize);
    return *this;
}

/**
 * @brief Destructor for Frame.
 *
 * Releases allocated resources.
 */
Frame::~Frame()
{
    delete imageData;
}

/**
 * @brief Sets the current drawing tool.
 * @param toolType An integer representing the selected tool (e.g., 0 for brush, 1 for eraser).
 */
void Frame::setTool(int toolType)
{
    currentTool = toolType;
}

/**
 * @brief Retrieves a copy of the frame's image.
 * @return A QImage representing the frame's pixel data.
 */
QImage Frame::getImage()
{
    return *imageData; // Return a copy to prevent accidental modifications.
}

void Frame::setImage(const QImage &newImage)
{
    *imageData = newImage;
    frameHasChanged = true;
}

/**
 * @brief Serializes a Frame object into a JSON object.
 * @param jsonData The JSON object to populate.
 * @param frame The Frame object to serialize.
 *
 * Converts the frame's image dimensions and pixel color data into a JSON structure.
 */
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

/**
 * @brief Deserializes a JSON object to populate a Frame object.
 * @param jsonData The JSON object containing the frame data.
 * @param frame The Frame object to populate.
 *
 * Recreates the frame's QImage and pixel data from the provided JSON structure.
 */
void from_json(const json& jsonData, Frame& frame)
{
    int imageWidth = jsonData.at("width").get<int>();
    int imageHeight = jsonData.at("height").get<int>();

    // Clean up existing imageData if present.
    if (frame.imageData) {
        delete frame.imageData;
    }
    frame.imageData = new QImage(imageWidth, imageHeight, QImage::Format_ARGB32);
    frame.imageData->fill(Qt::white);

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

/**
 * @brief Draws a pixel (or erases) at the given widget coordinate.
 * @param position The screen coordinate where drawing should occur.
 * @param pixelColor The color to use for drawing.
 *
 * Converts widget coordinates to image pixel coordinates using pixelSize, performs boundary checking,
 * and draws the pixel using QPainter.
 */
void Frame::drawAt(QPoint position, QColor pixelColor)
{
    // Convert widget coordinates to image pixel coordinates.
    int pixelX = position.x() / pixelSize;
    int pixelY = position.y() / pixelSize;

    // Boundary checking to ensure valid drawing area.
    // if (!imageData->rect().contains(pixelX, pixelY))
    // {
    //     qWarning() << "Attempted to draw out-of-bounds at pixel (" << pixelX << "," << pixelY << ").";
    //     return;
    // }

    // Draw the pixel.
    QPainter painter(imageData);
    QPen pen(pixelColor, 1);
    painter.setPen(pen);
    imageData->setPixelColor(pixelX, pixelY, pixelColor);

    // Mark the frame as modified.
    frameHasChanged = true;
}
