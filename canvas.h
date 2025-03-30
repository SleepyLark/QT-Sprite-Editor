#ifndef CANVAS_H
#define CANVAS_H
#include <QWidget>
#include <QColor>
#include <QMouseEvent>
#include "frame.h"

class Canvas: public QWidget
{
    Q_OBJECT

public:

    enum Tool {
        Pencil,
        Eraser,
        Rectangle,
        Circle,
        Eyedropper,
        PaintBucket
    };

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
    void toggleShowOnionLayer();

    QImage setOpacity(QImage& frame, double opacity);
    /**
     * @brief setONionLayers: Sets the onion skin layers to be displayed.
     * Accepts a list of QImages that will be rendered with
     * reduced opacity behind the current frame.
     * @param frames A QVector of QImage objects representing onion layers.
     */
    void setOnionLayers(QVector<QImage> beforeFrames, QVector<QImage> afterFrames);

    /**
     * @brief floodFill
     * @param x
     * @param y
     * @param oldColor
     * @param newColor
     *
     * Richard Will comment this later
     */
    void floodFill(int x, int y, QColor oldColor, QColor newColor);


private:

    // pointer to the current Frame (model) being edited and displayed.
    Frame *currentFrame;
    // the currently selected drawing color used by the brush tool.
    QColor currentColor;
    // indicates the active drawing tool
    Tool currentTool;
    // tracks whether the user is currently performing a drawing action.
    bool drawing;
    // local copy of the frame's image data used for rendering in the view.
    QImage image;
    // number of screen pixels used to display one image pixel
    int pixelWidth;
    int pixelHeight;
    // button to toggle
    // QPushButton *showOnionLayer;
    // // how many layers before/after to show
    // int numberOfOnionLayers = 1;
    // // user can set # of layers
    // QSpinBox *onionLayerSpinbox;
    // holds frames infront of current
    QVector<QImage> onionLayersBefore;
    // holds frames after current
    QVector<QImage> onionLayersAfter;
    // internal toggle
    bool onionVisible = false;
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

public slots:
    /**
     * @brief setColor: Sets the drawing color used when the brush tool is active.
     * @param color The QColor to use for drawing.
     */
    void setColor(const QColor &color);


private slots:

    /**
     * @brief onFrameChanged: Slot triggered when the associated frame's
     * image data is modified. Updates the internal image and triggers a
     * repaint to reflect changes in the view. This is typically
     * connected to the Frame's frameChanged() signal.
     */
    // void onFrameChanged();

signals:
    /**
     * @brief frameChanged: Signal emitted when the canvas image is modified
     * by user input. Typically used to notify other components
     * that the current frame has changed.
     */
    // void frameChanged();

    /**
     * @brief colorPicked
     * @param color
     * For eye dropper
     */
    void colorPicked(const QColor &color);
};

#endif // CANVAS_H
