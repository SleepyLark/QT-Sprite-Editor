#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "animationpreview.h"
#include "canvas.h"
#include "framepanel.h"
#include "sprite.h"
#include "canvas.h"
#include "dialog.h"
#include "frame.h"
#include "animationpreview.h"
#include <QColor>
#include <QColorDialog>

using std::string;

// ColorPicker implemenation here in the cpp

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(Sprite* model, QWidget *parent = nullptr);
    ~MainWindow();

    /**
     * @brief saveProject: Saves the entire sprite project with all the frame data within the file: The Extention: ".ssp"
     */
    void saveProject();

    /**
     * @brief loadProject: Loads a given sprite project with all the frame data within the file: The Extention: ".ssp"
     */
    void loadProject();

    void swapToLastColorLeft();

    void swapToLastColorRight();

private slots:

    /**
     * @brief quitWithoutSavingWarning: Warns the user when closing the window that they have unsaved changes
     */
    // void quitWithoutSavingWarning();

    /**
     * @brief loadWithoutSavingWarning: Warns the user when loading a new file that they have unsaved changes
     */
    // void loadWithoutSavingWarning();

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

    void onEyedropperColorPicked(const QColor &pickedColor);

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
     */
    void frameRemoved(int index);

    /**
     * @brief canvasUpdate: Receives a signal from sprite to let it know to update currently drawn canvas.
     */
    void canvasUpdate();

private:
    /**
     * @brief ui: The Frame Sprite Editor itself
     */
    Ui::MainWindow* ui;
    Sprite* sprite;
    Canvas* canvas;
    Dialog* dialog;
    bool changed;
    QColor lastColorLeft;
    QColor lastColorRight;
    AnimationPreview* animationPreview;
    QString projectName;
    QWidget* backgroundWidget;

    /**
     * @brief canvas: The Canvas which the user draws upon
     */
    //QPainter canvas;


    /**
     * @brief animationPreview: Previews the current frames in a panel
     */
    //QWidget animationPreview;

    /**
     * @brief frames: The frames of the sprite editor
     */
    //QWidget frames;

    /**
     * @brief dialogWindow: For the save and close warnings
     */
    //QDialog dialogWindow;

    /**
     * @brief currentColor: The current color of the brush in the drawingToolBar
     */
    //QColor currentColor;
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
     * @brief colorChanged
     * @param color
     *
     * Send a Signal to canvas to update the color of the brush
     */
    void colorChanged(const QColor &color);

    /**
     * @brief updateFrameIndex: Emits to the sprite to let it know to update the value of current index.
     * @param newIndex: The new value for current index.
     */
    void updateFrameIndex(int newIndex);

};
#endif // MAINWINDOW_H
