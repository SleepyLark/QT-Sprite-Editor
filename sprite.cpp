#include "sprite.h"

#include "frame.h"
#include "json.h"
#include <fstream>
#include <iostream>
#include <vector>

using json = nlohmann::json;
using std::vector;
using std::ifstream;
using std::ofstream;
using std::string;
using std::to_string;

Sprite::Sprite():height(0), width(0), fps(0), currentFramesIndex(0) {}

Sprite::Sprite(int height, int width, int fps): height(height), width(width), fps(fps), currentFramesIndex(0) {}

void Sprite::save(string filename)
{
    ofstream outputFile(filename+".spp");
    if(outputFile.is_open())
    {
        json jsonData = *this;

        outputFile << std::setw(4) << jsonData;
        outputFile.close();
    }
    else
    {
        // couldn't write to file
        // emit saveError();
    }
}

void Sprite::load(string filename) // NOT FINISHED
{
    ifstream inputFile(filename);
    if(inputFile.is_open())
    {
        json jsonToLoad;
        inputFile >> jsonToLoad;

        // TODO: probably need to do error handling as well
        // (ex. improper values, missing data members in JSON, etc.)
        // either could check it here or handle it in `from_json()` and throw an exception from there.
        *this = jsonToLoad.get<Sprite>();
    }
    else
    {
        // file doesn't exist or couldn't be opened
        // emit loadError();
    }
}

void to_json(json& jsonData, const Sprite& sprite)
{
    jsonData = json{
                {"height",sprite.height},
                {"width",sprite.width},
                {"fps",sprite.fps}
                //{"frames",sprite.frames} // Frame needs to have a to_json() method for this to work
    };
}

void from_json(const json& jsonData, Sprite& sprite)
{
    jsonData.at("height").get_to(sprite.height);
    jsonData.at("width").get_to(sprite.width);
    jsonData.at("fps").get_to(sprite.fps);

    // there may be a way to get it to load a json for a list of a specific object, but for now this way works too
    // similar to how copy constructors work, we'll need to get the data from the json and use it to make a new Frame to be added to the list
    vector<Frame> framesToLoad;
    for (const auto& framesJson : jsonData.at("frames"))
    {
        Frame frameToAdd;  // Create a temporary Frame object

        // TODO: do whatever work needs to be done for this to work

        framesToLoad.push_back(frameToAdd);  // Add the frame to the temporary vector.
    }

    sprite.frames = framesToLoad; // replace vector with our new vector of frames.

    //need a signal to send current frame to canvas/frame
}

int Sprite::getHeight()
{
    return height;
}

int Sprite::getWidth()
{
    return width;
}

int Sprite::getFPS()
{
    return fps;
}

vector<Frame> Sprite::getAllFrames()
{
    return frames;
}

Frame Sprite::getFrame()
{
    return frames.at(currentFramesIndex);
}
