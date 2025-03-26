#ifndef SPRITEAPP_H
#define SPRITEAPP_H

#include "frame.h"
#include <vector>

class SpriteApp
{
private:
    int height;                // Height of the image
    int width;                 // Weidth of the image
    std::vector<Frame> frames; // The Frame data of the Sprite
    int fps;                   // The given frames per second in the creation of the sprite

public:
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
