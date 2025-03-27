#ifndef SPRITE_H
#define SPRITE_H

#include "frame.h"
#include "json.h"
#include <vector>

using json = nlohmann::json;

/**
 * @class Sprite
 * @brief The Sprite class
 */
class Sprite
{
    Q_OBJECT

private:
    int height;                // Height of the image
    int width;                 // Weidth of the image
    std::vector<Frame> frames; // The Frame data of the Sprite
    int fps;                   // The given frames per second in the creation of the sprite
    int currentFramesIndex;    // The index in the frames vector which the current shown frame is at

public:

    /**
     * @brief Sprite default constructor. Sets all values to 0; Needed inorder to use the JSON library
     */
    Sprite();

    /**
     * @brief Sprite The whole animation of the sprite which holds all the frames, all the data, all the fps.
     * @param height the height of the sprite
     * @param width the width of the sprite
     * @param fps the speed at which the sprite's animation plays out (in frames per second)
     */
    Sprite(int height, int width, int fps);

    /**
     * @brief save Converts the sprite into a JSON string then saves it to the file given by filename
     * @param filename The name of the file to save to
     */
    void save(std::string filename);

    /**
     * @brief load Imports the JSON string stored in the given file, then deserializes the object
     * @param: filename The name of the file to load from
     */
    void load(std::string filename);

    /**
     * @brief getHeight Returns the height of the sprite
     * @return Height of sprite
     */
    int getHeight();

    /**
     * @brief getWidth Returns the width of the sprite
     * @return Width of sprite
     */
    int getWidth();

    /**
     * @brief getFPS Returns the fps of the sprite
     * @return FPS (frames per second) of sprite
     */
    int getFPS();

    /**
     * @brief getAllFrames Returns the vector containing all of the frames in the sprite
     * @return Vector containg all of the frames in the sprite
     */
    std::vector<Frame> getAllFrames();

    /**
     * @brief getFrame Returns the currently selectly frame in the sprite
     * @return The currently selected frame in the sprite
     */
    Frame getFrame();

    /**
     * @brief to_json: method called by the JSON library to generate a dictionary of data members to be saved as a JSON object. Should be called when using '='.
     * @param jsonData the JSON object to save to.
     * @param sprite the Sprite object to get data from
     */
    friend void to_json(json& jsonData, const Sprite& sprite);

    /**
     * @brief from_json method called by the JSON library to extract data from a JSON to a specific object type. Called when using 'get<your_type>()'. Object needs to be default constructible according to the docs.
     * @param jsonData the JSON object to load from.
     * @param sprite the sprite object to put new values to.
     */
    friend void from_json(const json& jsonData, Sprite& sprite);

signals:

    /**
     * @brief saveError This signal is called if there is an error while saving
     */
    void saveError();

    /**
     * @brief loadError This signal is called if there is an error while loading
     */
    void loadError();

public slots:
    void saveSprite(const QString& fileName);

};

#endif // SPRITE_H
