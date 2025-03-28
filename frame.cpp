#include "frame.h"
#include "json.h"
#include <vector>
#include <QColor>
#include <Qrect>
#include <QPoint>
#include <QPainter>
#include <QMouseEvent>

/**
 * @file frame.cpp
 * @brief CPP file for the Frame class. Frame is mostly responisble for serializing
 * & deserializing the pixel data needed for a sprite frame using the nohlmann json library.
 *
 */

using json = nlohmann::json;

Frame::Frame()
{
    //defaults the flag to false to indicate no changes have been made.
    frameHasChanged = false;

    /* Creates a Qimage for pixel manipulation. I have arbitrarily decided to use 32 x 32 as that is a classic pixel size,
    * but we can change it or possible allow the user to edit the numnber of pixels at a later date.
    */
    imageData = new QImage( 32, 32, QImage::Format_ARGB32);
}

Frame::Frame(int width, int height)
{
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
    @brief setTool: Sets the active drawing tool.
    @param toolType An integer representing the selected tool (e.g., 0 = brush, 1 = eraser, ect.).

*/
void Frame::setTool(int toolType)
{
    currentTool = toolType;
}

QImage Frame::getImage()
{
    return *imageData;
}

void to_json(json& jsonData, const Frame& frame)
{
    jsonData = json();
    //width
    jsonData["width"] = frame.imageData->width();
    //height
    jsonData["height"] = frame.imageData->width();
    // QImage data that holds RGBA values.
    jsonData["colors"] = json::array();
    for (int row = 0; row < frame.imageData->height(); row++)
    {
        json rowPixels = json::array();
        for (int column=0; column < frame.imageData->width(); column++)
        {
            QPoint currentPixel(row,column);
            QColor currentColor = frame.imageData->pixelColor(currentPixel);
            rowPixels.push_back({currentColor.red(), currentColor.green(), currentColor.blue(), currentColor.alpha()});
        }
        jsonData["colors"].push_back(rowPixels);
    }
}

void from_json(const json& jsonData, Frame& frame)
{
    //retrieves width
    int imageWidth = jsonData.at("width").get<int>();
    //retrieces height
    int imageHeight = jsonData.at("height").get<int>();

    //retrieve the Qimage
    frame.imageData = new QImage(imageWidth, imageHeight, QImage::Format_ARGB32);

    //retrieve individual pixels
    const json& pixelData = jsonData.at("colors");
    for (int row = 0; row < frame.imageData->height(); row++)
    {
        const json& rowPixels = pixelData.at(row);
        for (int columns=0; columns < frame.imageData->width(); columns++)
        {
            //Get QColor values (RGBA)
            std::vector<int> rgbData = rowPixels.at(columns).get<std::vector<int>>();
            if (rgbData.size() >=4)
            {
                //Create QColor from values
                QColor pixelColor(rgbData[0], rgbData[1],rgbData[2], rgbData[3]);
                //set pixels
                frame.imageData->setPixelColor(columns,row,pixelColor);
            }
        }
    }
}

/**
    @brief drawAt: Draws a pixel or erases at the given screen position. Converts widget coordinates to image pixel space using pixelSize.
    @param position The screen position where drawing should occur.
*/
void Frame::drawAt(QPoint position, QColor pixelColor)
{
    // get mouse position
    int px = position.x() / pixelSize;
    int py = position.y() / pixelSize;

    //Create Qcolor for colors, get brush
    QPainter painter(imageData);
    QPen Brush(pixelColor, 1);
    painter.setPen(Brush);

    //sets color
    imageData->setPixelColor(px, py, pixelColor);

    //emit frameChanged();
    frameHasChanged = true;
}
