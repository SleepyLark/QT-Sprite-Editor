#ifndef FRAME_H
#define FRAME_H

#include <QImage>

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
     * @brief toJSON: Converts the Frame into a JSON formated string for saving
     * @return the JSON represntation of this frame
     */
    std::string toJSON();
};

#endif // FRAME_H
