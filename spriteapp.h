#ifndef SPRITEAPP_H
#define SPRITEAPP_H

#include "frame.cpp"
#include <vector>

class SpriteApp
{

private:
    int height;     // Height of the image
    int width;      // Weidth of the image
    std::vector<Frame> frames;      // The Frame data of the Sprite
    int fps;        // The given frames per second in the creation of the sprite

public:

    /**
     * @brief SpriteApp: The whole animation of the sprite which holds all the frames, all the data, all the fps.
     */
    SpriteApp();

    /**
     * @brief save: Saving to JSON
     */
    void save();

    /**
     * @brief load: Loading to JSON
     */
    void load();

};

#endif // SPRITEAPP_H
