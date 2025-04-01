// Reviewed by Teagan Matthews
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "animationpreview.h"
#include "canvas.h"
#include "sprite.h"
#include "canvas.h"
#include "dialog.h"
#include "animationpreview.h"
#include <QColor>
#include <QColorDialog>
#include "frame.h"
#include <vector>

QT_BEGIN_NAMESPACE
namespace Ui
{
class MainWindow;
}
QT_END_NAMESPACE

/**
 * @brief The MainWindow class This class is the main point for the Sprite Editor
 * It connects all of the classes involved with the view with classes invovled with the model,
 * and sends data between them. This class also handles data processing between the view and model
 *
 * Contributors:
 * Last Modified March 31st 2025
 *
 * Written by: Arnaud Cavalletto, Skyler Fitzgerald, Teagan Matthews,
 * Jack Pendergast, Kyleigh Messinger, and Richard Vo
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    /**
     * @brief MainWindow Constructor for MainWindow
     * @param model the Sprite being edited
     * @param parent the parent object
     */
    MainWindow(Sprite* model, QWidget *parent = nullptr);

    /**
     * @brief ~MainWindow destructor for MainWindow
     */
    ~MainWindow();

    /**
     * @brief saveProject: Saves the entire sprite project with all the frame data within the file: The Extention: ".ssp"
     */
    void saveProject();

    /**
     * @brief loadProject: Loads a given sprite project with all the frame data within the file: The Extention: ".ssp"
     */
    void loadProject();

    /**
     * @brief swapToLastColorLeft Swaps the color shown in the left color button to the last color selected
     */
    void swapToLastColorLeft();

    /**
     * @brief swapToLastColorRight Swaps the color shown in the right color button to the last color selected
     */
    void swapToLastColorRight();

private slots:
    /**
     * @brief saveTriggered: Called when the save option is clicked within the File menu. Opens the dialog box to get
     * filename then emits a signal to sprite model to save data to given filename.
     */
    void saveTriggered();

    /**
     * @brief loadTriggered: Called when load option is clicked within the File menu.
     * Opens a QFileDialog to handle file selection.
     */
    void loadTriggered();

    /**
     * @brief newTriggered: Called when new option is clicked within File menu.
     * Asks if user wants to save their current sprite if any changes have been made
     * then loads a new sprite.
     */
    void newTriggered();

    /**
     * @brief changedStatus: Queries the sprite(model) to see if there have been any changes applied to it.
     * @param changed: If the sprite has been changed or not.
     */
    void changedStatus(bool changed);

    /**
     * @brief Handles the activation of the color picker tool.
     */
    void onColorChanged(const QColor &color, bool fromHistory, bool fromEyedropper);

    /**
     * @brief onEyedropperColorPicked Set the color in the left color button to the color selected by the ColorPicker tool
     * @param pickedColor The color selected by the ColorPicker tool
     */
    void onEyedropperColorPicked(const QColor &pickedColor);

    /**
     * @brief handleOnionLayerInput This method sets the sprite editor to show 'onion layers' on the canvas, layering
     * other frames onto the Canvas with the pixels set to semi-transparent
     * @param numberOfLayers The number of onion skin layers to show
     */
    void handleOnionLayerInput(int numberOfLayers);

    /**
     * @brief loadAllFrames loop through and add all frames to the preview. Use only when loading
     */
    void loadAllFrames();

    /**
     * @brief frameAdded Lets GUI know a frame has been added and it needs to rerender frame container.
     */
    void frameAdded();

    /**
     * @brief selectFrame: Handles when the spin box tied to choosing current frame is changed and makes that the currently shown frame on the canvas
     * and emits the signal(\ref updateFrameIndex).
     * @param index: The index of the frame to be selected
     */
    void selectFrame(int index);

    /**
     * @brief frameRemoved: Removes currently selected frame from frame container
     * @param index The index of the frame to remove
     */
    void frameRemoved(int index);

    /**
     * @brief canvasUpdate: Receives a signal from sprite to let it know to update currently drawn canvas.
     * @param currentIndex The current frame index which the sprite editor is showing
     */
    void canvasUpdate(int currentIndex);

    /**
     * @brief updateCurrentFrameIndex Updates the current frame index to match the current frame
     * @param currentFrameIndex The new current frame index
     */
    void updateCurrentFrameIndex(int currentFrameIndex);

    /**
     * @brief updateTotalFrames Updates the total number of frames in the sprite
     * @param totalFrames The new total number of frames
     */
    void updateTotalFrames(int totalFrames);

    /**
     * @brief updateFrames Updates the vector of frames in the sprite
     * @param frames The new vector of frames
     */
    void updateFrames(std::vector<Frame*> frames);

private:
    Ui::MainWindow* ui; // The frame sprite editor itself
    Sprite* sprite; // The sprite being edited
    Canvas* canvas; // The canvas showing the current sprite
    Dialog* dialog; // The dialog popup used to interact with the user
    bool changed; // Tracks if there are any unsaved changes in the sprite
    QColor lastColorLeft; // Color in the left color button
    QColor lastColorRight; // Color in the right color button
    AnimationPreview* animationPreview; // Runs the animation preview of the sprite
    QString projectName; // The name of the file to save the sprite to
    QWidget* backgroundWidget; // Manages the background
    int currentFrameIndex; // Tracks the current frame shown/edited by the sprite editor
    int totalFramesInSprite; // Tracks the total number of frames in the sprite
    std::vector<Frame*> spriteFrames; // Tracks the frames in the current sprite


signals:
    /**
     * @brief spriteSave: Emitted when a filename is given to the file save dialog box.
     * @param fileName: the filename to save given as a QString.
     */
    void spriteSave(const QString& fileName);

    /**
     * @brief spriteLoad: Emitted when a file is selected from the load dialog box.
     * @param fileName: the filename to load given as a QString.
     */
    void spriteLoad(const QString& fileName);

    /**
     * @brief spriteNew: Emitted when a new sprite is requested to be created.
     */
    void spriteNew(int height, int width);

    /**
     * @brief requestChangedStatus: Emitted when view needs to check if the sprite(model) has changed.
     */
    void requestChangedStatus();

    /**
     * @brief colorChanged Send a Signal to canvas to update the color of the brush
     * @param color The color of the brush
     */
    void colorChanged(const QColor &color);

    /**
     * @brief updateFrameIndex: Emits to the sprite to let it know to update the value of current index.
     * @param newIndex: The new value for current index.
     */
    void updateFrameIndex(int newIndex);
};
#endif // MAINWINDOW_H
