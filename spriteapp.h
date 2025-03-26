#ifndef SPRITEAPP_H
#define SPRITEAPP_H

#include "frame.h"
#include "json.h"
#include <vector>

using json = nlohmann::json;

class SpriteApp
{
private:
    int height;                // Height of the image
    int width;                 // Weidth of the image
    std::vector<Frame> frames; // The Frame data of the Sprite
    int fps;                   // The given frames per second in the creation of the sprite

public:

    /**
     * @brief SpriteApp: default constructor. Sets all values to 0; Needed inorder to use the JSON library
     */
    SpriteApp();

    /**
     * @brief SpriteApp: The whole animation of the sprite which holds all the frames, all the data, all the fps.
     */
    SpriteApp(int height, int width, int fps);

    /**
     * @brief save: Saving to JSON
     */
    void save(std::string filename);

    /**
     * @brief load: Loading to JSON
     */
    void load(std::string filename);

    /**
     * @brief getHeight
     * @return Height of sprite
     */
    int getHeight();

    /**
     * @brief getWidth
     * @return Width of sprite
     */
    int getWidth();

    /**
     * @brief getFPS
     * @return FPS (frames per second) of sprite
     */
    int getFPS();

    /**
     * @brief getAllFrames
     * @return
     */
    std::vector<Frame> getAllFrames();
    Frame getFrame();

    /**
     * @brief to_json: method called by the JSON library to generate a dictionary of data members to be saved as a JSON object. Should be called when using '='.
     * @param jsonData the JSON object to save to.
     * @param sprite the Sprite object to get data from
     */
    friend void to_json(json& jsonData, const SpriteApp& sprite);

    /**
     * @brief from_json method called by the JSON library to extract data from a JSON to a specific object type. Called when using 'get<your_type>()'. Object needs to be default constructible according to the docs.
     * @param jsonData the JSON object to load from.
     * @param sprite the sprite object to put new values to.
     */
    friend void from_json(const json& jsonData, SpriteApp& sprite);

signals:

    /**
     * @brief saveError This signal is called if there is an error while saving
     */
    void saveError();

    /**
     * @brief loadError This signal is called if there is an error while loading
     */
    void loadError();

};

#endif // SPRITEAPP_H
