#include "sprite.h"
#include "frame.h"
#include "json.h"
#include <fstream>
#include <vector>

//TODO: ADD COPY CONSTRUCTOR
using json = nlohmann::json;
using std::vector;
using std::ifstream;
using std::ofstream;
using std::string;

Sprite::Sprite(QObject *parent)
    : QObject{parent},height(0), width(0),frames({}), fps(0),changesMade(false), currentFrameIndex(0){}

Sprite::Sprite()
    : QObject{nullptr}, height(0), width(0),frames({}), fps(0), changesMade(false), currentFrameIndex(0) {}

Sprite::Sprite(int width, int height, int fps)
    : height(height), width(width), frames({}), fps(fps), currentFrameIndex(0)

    {
        addFrame();
    }

Sprite::~Sprite()
{
    for(Frame* frame : frames)
    {
        delete frame;
    }
}

void Sprite::save(string filename)
{
    ofstream outputFile(filename);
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
        from_json(jsonToLoad, *this);

        inputFile.close();
    }
    else
    {
        // file doesn't exist or couldn't be opened
        // emit loadError();
    }
}

int Sprite::getHeight()
{
    return this->height;
}

int Sprite::getWidth()
{
    return this->width;
}

int Sprite::getFPS()
{
    return this->fps;
}

void Sprite::setHeight(int height)
{
    this->height = height;
}

void Sprite::setWidth(int width)
{
    this->width = width;
}

void Sprite::setFPS(int fps)
{
    this->fps = fps;
}

int Sprite::getTotalFrames()
{
    return this->frames.size();
}

vector<Frame*>* Sprite::getAllFrames()
{
    return &this->frames;
}

Frame* Sprite::getFrame(int index)
{
    return frames.at(index);
}

int Sprite::getCurrentIndex(){
    return this->currentFrameIndex;
}

Frame* Sprite::getCurrentFrame()
{
    return frames.at(currentFrameIndex);
}


void Sprite::addFrame()
{
    Frame* newFrame = new Frame(width,height);
    frames.emplace_back(newFrame);
}

void Sprite::insertFrame(int index)
{
    if(index < 0 || index >= frames.size())
    {
        index = 0;
    }
    Frame* newFrame = new Frame(width,height);
    frames.emplace(frames.begin() + index, newFrame);
}

void Sprite::removeFrame(int index)
{
    if(index < 0 || index >= frames.size())
    {
        frames.pop_back();
    }
    else
    {
        frames.erase(frames.begin() + index);
    }
}

void to_json(json& jsonData, const Sprite& sprite)
{
    jsonData = json{
                {"height",sprite.height},
                {"width",sprite.width},
                {"fps",sprite.fps},
                {"frames",json::array()}
    };

    for(auto frame : sprite.frames)
    {
        if(frame)
        {
            json frameJson = *frame;
            jsonData.at("frames").push_back(frameJson);
        }
    }
}

void from_json(const json& jsonData, Sprite& sprite)
{
    jsonData.at("height").get_to(sprite.height);
    jsonData.at("width").get_to(sprite.width);
    jsonData.at("fps").get_to(sprite.fps);

    // there may be a way to get it to load a json for a list of a specific object, but for now this way works too
    // similar to how copy constructors work, we'll need to get the data from the json and use it to make a new Frame to be added to the list
    vector<Frame*> framesToLoad = vector<Frame*>();
    for (const auto& framesJson : jsonData.at("frames"))
    {
        Frame* loadedFrame = new Frame(framesJson.get<Frame>());
        framesToLoad.push_back(loadedFrame);  // Add the frame to the temporary vector.
    }

    sprite.frames = framesToLoad; // replace vector with our new vector of frames.
}

void Sprite::saveSprite(const QString& fileName)
{
    string file = fileName.toStdString();
    save(file);
}

void Sprite::loadSprite(const QString& fileName)
{
    string file = fileName.toStdString();
    load(file);
    this->currentFrameIndex = 0;
    emit indexChanged();
}

void Sprite::changedStatusRequested()
{
    emit hasChanged(changesMade);
}

 void Sprite::newSpriteRequested(int height, int width)
{
     this->height = height;
     this->width = width;
     this->currentFrameIndex=0;
     this->frames.clear();

     addFrame();
     emit indexChanged();
 }

void Sprite::addFrameRequested(){
    if(currentFrameIndex == (int)frames.size()-1)
    {
        addFrame();
    }
    else
    {
        insertFrame(getCurrentIndex());
    }
    currentFrameIndex++;
    emit indexChanged();
}

void Sprite::updateIndex(int newIndex){
    currentFrameIndex = newIndex;
    emit indexChanged();
}

void Sprite::removeFrameRequested(){
    removeFrame(currentFrameIndex);
    if(currentFrameIndex == 0 && frames.size() <= 1){
        addFrame();
        return;
    }
    if(currentFrameIndex == 0){
        return;
    }
    currentFrameIndex--;
    emit indexChanged();
}
