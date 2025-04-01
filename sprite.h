/**
 * Written By Skyler Fitzgerald
 * Last Modified March 31st 2025
 *
 * Reviewed by John Pendergast
 */


#ifndef SPRITE_H
#define SPRITE_H

#include "frame.h"
#include "json.h"
#include <vector>
#include <QObject>

//this includes the json and uses the importaed library

using json = nlohmann::json;

/**
 * @class Sprite
 * @brief The Sprite class
 *
 * Written by: Arnaud Cavalletto, Teagan Matthews, and Skyler Fitzgerald
 */
class Sprite : public QObject
{
    Q_OBJECT

private:
    int height;                // Height of the image
    int width;                 // Width of the image
    std::vector<Frame*> frames; // The Frame data of the Sprite
    int fps;                   // The given frames per second in the creation of the sprite
    bool changesMade;          // Tracks if a sprite has had any changes made to it
    int currentFrameIndex;    // The index in the frames vector which the current shown frame is at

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

public:

    /**
     * @brief Sprite default constructor. Sets all values to 0; Needed inorder to use the JSON library
     */
    Sprite();

    /**
     * @brief Sprite Constructs the model.
     * @param parent The QObject that holds this object
     */
    explicit Sprite(QObject *parent = nullptr);

    /**
     * @brief Sprite The whole animation of the sprite which holds all the frames, all the data, all the fps.
     * @param height the height of the sprite
     * @param width the width of the sprite
     * @param fps the speed at which the sprite's animation plays out (in frames per second)
     */
    Sprite(int height, int width, int fps); // probably doesn't need this constructor since I believe this is built first in 'main.cpp' so we won't know what the size is until after the user says.

    /**
     * @brief Destructor
     */
    ~Sprite();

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
     * @brief getTotalFrames Returns number of all frames
     * @return size of the vector of frames
     */
    int getTotalFrames();

    /**
     * @brief getAllFrames Returns the vector containing all of the frames in the sprite
     * @return Vector containg all of the frames in the sprite
     */
    std::vector<Frame*>* getAllFrames();

    /**
     * @brief getFrame Returns the frame at the index in the sprite's vector
     * @param index position in vector
     * @return The frame at the index in the sprite
     */
    Frame* getFrame(int index);

    /**
     * @brief getCurrentIndex Returns the index of the currently selected frame.
     * @return Index of currently selected frame.
     */
    int getCurrentIndex();

    /**
     * @brief getCurrentFrame Returns the currently selected frame based on currentFrameIndex
     * @return The currently selected frame.
     */
    Frame* getCurrentFrame();

    /**
     * @brief addFrame add a new empty Frame to the end of the vector
     */
    void addFrame();

    /**
     * @brief insertFrame inserts a new empty Frame to the vector
     * @param index where to add it in the vector, default and out-of-range numbers will append a Frame to the end.
     */
    void insertFrame(int index);

    /**
     * @brief removeFrame removes a Frame from the vector
     * @param index where to add it in the vector, default and out-of-range numbers will delete the Frame to the end.
     */
    void removeFrame(int index=-1);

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
     * @brief hasChanged Sends if the sprite has changed since last saved
     * @param status True if the sprite has been changed since last save, false otherwise
     */
    void hasChanged(bool status);

    /**
     * @brief updateCurrentIndex Emmitted when the current frame index changes
     * @param currentIndex The new current frame index
     */
    void updateCurrentIndex(int currentIndex);

    /**
     * @brief updateTotalFrames Emitted when the total frames in the sprite changes
     * @param totalFrames The new total frames in the sprite
     */
    void updateTotalFrames(int totalFrames);

    /**
     * @brief updateFrames Emmitted when the frames vector changes
     * @param frames The vector of frames in the sprite class
     */
    void updateFrames(std::vector<Frame*> frames);

public slots:

    /**
     * @brief saveSprite Saves the sprite to the file defined by fileName
     * @param fileName the name of the file to save to
     */
    void saveSprite(const QString& fileName);

    /**
     * @brief loadSprite Loads the sprite to the file defined by fileName
     * @param fileName the name of the file to load from
     */
    void loadSprite(const QString& fileName);

    /**
     * @brief changedStatusRequested Checks to see if the sprite has been changed since the last save
     */
    void changedStatusRequested();

    /**
     * @brief newSpriteRequested Creates a 'new' sprite for the editor to work with
     * @param height The height of the new sprite
     * @param width The width of the new sprite
     */
    void newSpriteRequested(int height, int width);

    /**
     * @brief setHeight Sets the height of the sprite
     * @param height height (in pixels) of the sprite
     */
    void setHeight(int height);

    /**
     * @brief setWidth Sets the width of the sprite
     * @param width width (in pixels) of the sprite
     */
    void setWidth(int width);

    /**
     * @brief setFPS Sets the fsp of the sprite
     * @param fps
     */
    void setFPS(int fps);

    /**
     * @brief addFrameRequested Directs the sprite to add a frame
     */
    void addFrameRequested();

    /**
     * @brief updateIndex Updates the current frame index
     * @param newIndex the new current frame index
     */
    void updateIndex(int newIndex);

    /**
     * @brief removeFrameRequested Directs the sprite to remove a frame
     */
    void removeFrameRequested();
};

#endif // SPRITE_H
