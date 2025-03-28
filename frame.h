#ifndef FRAME_H
#define FRAME_H

#include "json.h"

#include <QImage>
#include <QMouseEvent>

using json = nlohmann::json;


class Frame{
private:
    // Checks to see if the frame is edited
    bool frameHasChanged;
     // QImage holds the RGBA values
    QImage* imageData;
    //Integer to represent the current tool/brush selected
    int currentTool;
    //Integer to keep track of pixel size
    int pixelSize;
    //Flag to recognize if we are currently drawing.
    bool drawing;
    // Stores RGBA values
    QColor pixelColor; //is this needed? it's currently not being used in the class


public:
    /**
     * @brief Frame: The frame with the pixel data
     */
    Frame();

    /**
     * @brief Frame The frame with the pixel data
     * @param width of the frame
     * @param height of the frame
     */
    Frame(int width, int height);

    Frame(const Frame &other);

    Frame &operator=(Frame other);

    /**
     * @brief Destructor
     */
    ~Frame();



    /**
     * @brief getImage
     * @return The image stored in Frame as QImage for the view to use
     */
    QImage getImage();

    /**
     * FOR DEBUGGING; MAKE PRIVATE LATER
     * Tracks the position and color in the canvas.
     */
    void drawAt(QPoint position, QColor pixelColor);

    //====[JSON]====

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

    void setTool(int toolType);
    void mousePressEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);
};

#endif // FRAME_H
