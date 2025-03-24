#ifndef DRAWINGTOOLBAR_H
#define DRAWINGTOOLBAR_H

#include <QToolBar>
#include <QAction>
#include <QObject>

/**
 * @class DrawingToolBar
 * @brief A toolbar providing drawing tools for the sprite editor.
 *
 * This toolbar allows users to select different drawing tools such as a brush,
 * an eraser, a paint bucket, and a color picker (eyedropper).
 */
class DrawingToolBar : public QToolBar
{
    Q_OBJECT

public:
    /**
     * @brief Constructs the DrawingToolBar with an optional parent widget.
     * @param parent The parent widget (optional, default is nullptr).
     */
    explicit DrawingToolBar(QWidget *parent = nullptr);

signals:
    /**
     * @brief Emitted when a tool is selected.
     * @param toolType An integer representing the selected tool.
     */
    void toolSelected(int toolType);

    /**
     * @brief Emitted when the color picker tool is activated.
     */
    void colorPicked();

private slots:
    /**
     * @brief Sets the brush tool as active.
     */
    void selectBrush();

    /**
     * @brief Sets the eraser tool as active.
     */
    void selectEraser();

    /**
     * @brief Sets the paint bucket tool as active.
     */
    void selectColorBucket();

    /**
     * @brief Activates the color picker tool (eyedropper).
     */
    void selectColorPicker();

private:
    QAction *brushAction;       ///< Action for selecting the brush tool.
    QAction *eraserAction;      ///< Action for selecting the eraser tool.
    QAction *colorBucketAction; ///< Action for selecting the paint bucket tool.
    QAction *colorPickerAction; ///< Action for selecting the color picker tool.
};

#endif // DRAWINGTOOLBAR_H
