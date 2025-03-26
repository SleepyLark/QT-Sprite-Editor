#include "spriteapp.h"
#include <fstream>
#include "frame.h"
#include <iostream>

using std::ifstream;
using std::ofstream;
using std::string;
using std::to_string;

SpriteApp::SpriteApp(int height, int width, int fps): height(height), width(width), fps(fps) {}

void SpriteApp::save(string filename)
{
    ofstream outputFile(filename);
    if(outputFile.is_open())
    {
        // get object parameters
        string spriteJSON = "{ \"height\":  " + to_string(height) + ", \"width\": " + to_string(width) + ", \"fps\": " + to_string(fps) + ", \"Frames\": [";
        // save to file
        for(Frame frame: frames)
        {
            spriteJSON += frame.toJSON();
        }
        spriteJSON += "]}";
        outputFile<<spriteJSON;
        outputFile.close();
    }
    else
    {
        emit saveError();
    }
}

void SpriteApp::load(string filename) // NOT FINISHED
{
    ifstream inputFile(filename);
    if(inputFile.is_open())
    {
        // get object parameters
        string spriteJSON = "{ \"height\":  " + to_string(height) + ", \"width\": " + to_string(width) + ", \"fps\": " + to_string(fps) + ", \"Frames\": [";
        // save to file
        for(Frame frame: frames)
        {
            spriteJSON += frame.toJSON();
        }
        spriteJSON += "]}";
        inputFile>>spriteJSON;
        inputFile.close();
    }
    else
    {
        emit loadError();
    }
}

