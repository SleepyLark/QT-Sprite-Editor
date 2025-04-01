//Reviewed by Arnaud Cavalletto


#ifndef CANVAS_H
#define CANVAS_H
#include <QWidget>
#include <QColor>
#include <QMouseEvent>
#include "frame.h"
#include "tool.h"

/**
 * @brief Class that creates a drawing canvas and handles the methods for using various tools on it.
 * Also sends the drawing information to the Frame(model) to update the model.
 *
 * Written by: Kyleigh Messinger and Richard Vo
 */
class Canvas: public QWidget
{
    Q_OBJECT

private:

    Frame *currentFrame; // pointer to the current Frame (model) being edited and displayed.
    QColor currentColor; // the currently selected drawing color used by the brush tool.
    Tool currentTool;    // indicates the active drawing tool
    bool drawing;        // tracks whether the user is currently performing a drawing action.
    QImage image;        // local copy of the frame's image data used for rendering in the view.
    int penSize = 1;     // controls how many pixels are filled per click
    int pixelSize = 10;  // conversion factor for converting pixel data from Image to Canvas
    QVector<QImage> onionLayersBefore;    // holds frames infront of current
    QVector<QImage> onionLayersAfter;     // holds frames after current
    bool onionVisible = false;            // internal toggle
    QPoint startPoint;  // Start position of the shape
    QPoint endPoint;    // Current end position while drawing

    /**
     * @brief draw: Draws on the canvas at the specified position.
     * This method delegates drawing behavior based on the currently
     * selected tool (e.g., brush, eraser. ect.) and color. The position is
     * expected in widget coordinates and will be translated to image
     * pixel space using the current pixel scale.
     * @param position: The QPoint in coordinates where the drawing occurs.
     */
    void drawAt(QPoint position);

    /**
     * @brief setTransparency: Changes transparency of all colored pixels in the image for onion skinning.
     * @param frame: The frame to change the alpha value of its pixels.
     * @param opacity: The alpha value to change it to.
     * @return the updated image with new alpha values.
     */
    QImage setTransparency(QImage& frame, double opacity);


public:

    /**
     * @brief Canvas: Constructs the Canvas widget for displaying and editing pixel art.
     * Initializes internal drawing state and sets default drawing tool and color.
     * @param parent Optional QWidget parent.
     */
    Canvas(QWidget *parent = nullptr);

    /**
     * @brief setTool: Sets the current drawing tool to be used (e.g., brush or eraser).
     * @param toolType Integer representing the selected tool (0 = brush, 1 = eraser).
     */
    void setTool(Tool toolType);

    /**
     * @brief setFrame: Assigns a Frame to the Canvas for editing and display.
     * @param frame Pointer to the Frame object representing the image data.
     */
    void setFrame(Frame *frame);

    /**
     * @brief setPenSize: Sets the size of the brush for the canvas.
     * @param size: The size to set the brush at.
     */
    void setPenSize(int size);

    /**
     * @brief paintEvent: Handles repainting of the canvas.
     * Called automatically by Qt when the widget needs to be updated.
     * Draws the current frame, including onion skin layers if enabled.
     * @param event The paint event triggering the update.
     */
    void paintEvent(QPaintEvent *event) override;

    /**
     * @brief mousePressEvent: Begins a drawing operation when the user presses the mouse.
     * @param event The mouse press event.
     */
    void mousePressEvent(QMouseEvent *event) override;

    /**
     * @brief mouseMoveEvent: Continues drawing while the mouse is moved with a button held.
     * @param event The mouse move event.
     */
    void mouseMoveEvent(QMouseEvent *event) override;

    /**
     * @brief mouseReleaseEvent: Ends the current drawing operation when the mouse is released.
     * @param event The mouse release event.
     */
    void mouseReleaseEvent(QMouseEvent *event) override;

    /**
     * @brief getCurrentImage: Returns a copy of the current canvas image.
     * This image reflects the latest state of the frame being edited.
     * @return QImage A copy of the image currently displayed.
     */
    QImage getCurrentImage() const;


    /**
     * @brief showOnionLayer: Enables or disables onion skin layer visibility.
     * Toggles whether onion skin frames are drawn behind the current frame.
     */
    void toggleShowOnionLayer(bool showOn);

    /**
     * @brief setONionLayers: Sets the onion skin layers to be displayed.
     * Accepts a list of QImages that will be rendered with
     * reduced opacity behind the current frame.
     * @param frames A QVector of QImage objects representing onion layers.
     */
    void setOnionLayers(QVector<QImage> beforeFrames, QVector<QImage> afterFrames);

   /**
    * @brief Fills a connected region of the canvas with a new color.
    * @param x The x-coordinate of the starting point.
    * @param y The y-coordinate of the starting point.
    * @param oldColor The color that should be replaced.
    * @param newColor The color to fill the region with.
    *
    * This method replaces all contiguous pixels of `oldColor` starting from
    * the given `(x, y)` coordinate with `newColor`.
    */
    void floodFill(int x, int y, QColor oldColor, QColor newColor);

   /**
    * @brief Clears the entire canvas.
    *
    * This method resets the canvas to its default state, typically by
    * filling it with a background color (e.g., white or transparent).
    */
    void clearCanvas();


public slots:
    /**
     * @brief setColor: Sets the drawing color used when the brush tool is active.
     * @param color The QColor to use for drawing.
     */
    void setColor(const QColor &color);

signals:
   /**
    * @brief Emitted when a color is picked using the eyedropper tool.
    * @param color The color that was picked.
    *
    * This signal is triggered when the user selects a color from the canvas.
    * It passes the selected color as a parameter, allowing other components
    * to react accordingly (e.g., updating the current brush color).
    */
    void colorPicked(const QColor &color);
};

#endif // CANVAS_H
