#ifndef FRAME_H
#define FRAME_H

#include "json.h"
#include <vector>
#include <QImage>

using json = nlohmann::json;


class Frame
{
private:
    bool frameHasChanged; // Checks to see if the frame is edited
    QImage imageData;     // The pixel values

public:
    /**
     * @brief Frame: The frame with the pixel data
     */
    Frame();

    // Unsure of QImage of how it works make sure to understand QImage before starting this
    // we probably don't even need this, idk

    /**
     * @brief drawPixel: This method allows for the user to draw on the frame
     * @param x: The x position on the frame
     * @param y: The y position on the frame
     * @param red: The RGB value R(ed)
     * @param green: The RGB value G(reen)
     * @param blue: The RGB value B(lue)
     * @param alpha: The transpaency value for the pixel
     */
    void drawPixel(int x, int y, int red, int green, int blue, int alpha);

    /**
     * @brief erasePixel: Erases a current pixel in the frame
     * @param x: The x position on the frame
     * @param y: The y position on the frame
     */
    void erasePixel(int x, int y);

    /**
     * @brief getImage
     * @return The image stored in Frame as QImage for the view to use
     */
    QImage getImage();

    /**
     * @brief to_json: method called by the JSON library to generate a dictionary of data members to be saved as a JSON object. Should be called when using '='.
     * @param jsonData the JSON object to save to.
     * @param frame the Frame object to get data from
     */
    friend void to_json(json& jsonData, const Frame& frame);

    /**
     * @brief from_json method called by the JSON library to extract data from a JSON to a specific object type. Called when using 'get<your_type>()'. Object needs to be default constructible according to the docs.
     * @param jsonData the JSON object to load from.
     * @param frame the Frame object to put new values to.
     */
    friend void from_json(const json& jsonData, Frame& frame);
};

#endif // FRAME_H
