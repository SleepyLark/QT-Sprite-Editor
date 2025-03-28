#ifndef FRAME_H
#define FRAME_H

#include "json.h"
#include <QImage>
#include <QMouseEvent>
#include <QColor>

// Alias for the JSON library for brevity.
using json = nlohmann::json;

/**
 * @class Frame
 * @brief Represents a single sprite frame with pixel data.
 *
 * The Frame class encapsulates a QImage for storing RGBA pixel data,
 * supports drawing operations, and handles JSON serialization/deserialization.
 * Extensive input validation and boundary checking ensure smooth animations.
 */
class Frame {
private:
    bool hasChanged;         ///< Flag indicating if the frame has been modified.
    QImage imageData;        ///< QImage storing RGBA pixel data.
    int currentTool;         ///< Integer representing the current drawing tool (e.g., 0 = brush, 1 = eraser).
    int pixelSize;           ///< Factor for converting widget coordinates to image pixel coordinates.
    bool isDrawing;          ///< True if a drawing operation is in progress.
    QColor currentPixelColor;///< (Optional) Stores current pixel color; currently not used.

public:
    /**
     * @brief Default constructor.
     *
     * Creates a 32x32 frame with a white background and initializes default state.
     */
    Frame();

    /**
     * @brief Constructs a Frame with the specified dimensions.
     * @param width The width of the frame.
     * @param height The height of the frame.
     */
    Frame(int width, int height);

    Frame(const Frame &other);

    Frame &operator=(Frame other);

    /**
     * @brief Destructor
     */
    ~Frame();



    /**
     * @brief Retrieves the current image data.
     * @return A QImage representing the frame's pixel data.
     */
    QImage getImage();

    /**
     * @brief Draws a pixel at the specified widget position.
     *
     * Converts the provided widget coordinates to image pixel coordinates using pixelSize,
     * checks boundaries to prevent errors, and sets the pixel to the specified color.
     *
     * @param position The position in widget coordinates where drawing should occur.
     * @param color The QColor to apply at the computed pixel location.
     */
    void drawAt(QPoint position, QColor color);

    //====[JSON Serialization/Deserialization]====
    /**
     * @brief Serializes the Frame object to JSON.
     * @param jsonData The JSON object to populate with frame data.
     * @param frame The Frame object to serialize.
     *
     * Converts image dimensions and pixel color data into a JSON structure.
     * NOTE: The original logic stores the width for both "width" and "height".
     */
    friend void to_json(json& jsonData, const Frame& frame);

    /**
     * @brief Deserializes a Frame object from JSON.
     * @param jsonData The JSON object containing frame data.
     * @param frame The Frame object to populate with data.
     */
    friend void from_json(const json& jsonData, Frame& frame);

    /**
     * @brief Sets the active drawing tool.
     * @param toolType An integer representing the selected tool.
     */
    void setTool(int toolType);

    // Mouse event handlers (for potential integration with a drawing canvas).
    void mousePressEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);
};

#endif // FRAME_H
