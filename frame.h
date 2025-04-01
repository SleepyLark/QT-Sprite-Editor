#ifndef FRAME_H
#define FRAME_H

#include "json.h"
#include <QImage>
#include <QColor>

// Alias for the JSON library.
using json = nlohmann::json;

// * Code reviewed by Skyler Fitzgerald
/**
 * @class Frame
 * @brief Represents a single sprite frame with pixel data.
 *
 * The Frame class encapsulates a dynamically allocated QImage for storing RGBA pixel data,
 * supports drawing operations, and handles JSON serialization/deserialization.
 * Extensive input validation and boundary checking ensure smooth animations.
 *
 * Written by: Arnaud Cavalletto, Skyler Fitzgerald, and Kyleigh Messinger
 */
class Frame {
private:
    bool frameHasChanged;         ///< Flag indicating if the frame has been modified.
    QImage* imageData;            ///< Pointer to a QImage storing RGBA pixel data.

public:
    /**
     * @brief Default constructor.
     *
     * Creates a 32x32 frame and initializes default state.
     */
    Frame();

    /**
     * @brief Constructs a Frame with the specified dimensions. Initializes a new Frame object with the specified dimensions and a white background.
     * @param width The width of the frame.
     * @param height The height of the frame.
     */
    Frame(int width, int height);

    /**
     * @brief Copy constructor. Performs a deep copy of the frame data.
     * @param other The Frame object to copy.
     */
    Frame(const Frame &other);

    /**
     * @brief Assignment operator.
     * @param other The Frame object to assign from.
     * @return Reference to the assigned Frame.
     */
    Frame &operator=(Frame other);

    /**
     * @brief Destructor.
     */
    ~Frame();

    /**
     * @brief Retrieves the current image data.
     * @return A QImage representing the frame's pixel data.
     */
    QImage getImage();

    /**
    * @brief Sets image data.
    */
    void setImage(const QImage &newImage);

    /**
     * @brief Draws a pixel at the specified widget position.
     *
     * Converts widget coordinates to image pixel coordinates,
     * checks boundaries to prevent errors, and sets the pixel to the specified color.
     *
     * @param position The position in widget coordinates where drawing should occur.
     * @param color The QColor to apply at the computed pixel location.
     */
    void drawAt(QPoint position, QColor color);

    // ====[JSON Serialization/Deserialization]====
    /**
     * @brief Serializes the Frame object to JSON.
     * @param jsonData The JSON object to populate with frame data.
     * @param frame The Frame object to serialize.
     *
     * Converts image dimensions and pixel color data into a JSON structure.
     */
    friend void to_json(json& jsonData, const Frame& frame);

    /**
     * @brief Deserializes a Frame object from JSON.
     * @param jsonData The JSON object containing frame data.
     * @param frame The Frame object to populate with data.
     */
    friend void from_json(const json& jsonData, Frame& frame);

};

#endif // FRAME_H
