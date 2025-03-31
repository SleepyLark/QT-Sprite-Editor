#ifndef ANIMATIONPREVIEW_H
#define ANIMATIONPREVIEW_H


#include <QWidget>
#include <QGraphicsView>
#include <QGraphicsScene>

class QTimer;
class Sprite;

/**
 * Written By John Pendergast
 * Last Modified March 31st 2025
 *
 * Reviewed by Richard Vo
 */


/**
 * @brief The AnimationPreview class provides a widget to preview sprite animations.
 *
 * This class manages an animation playback system using a QTimer to update frames
 * at a specified FPS. It interacts with a Sprite model and a QGraphicsView for rendering.
 */
class AnimationPreview : public QWidget
{
    Q_OBJECT


private:

    /**
     * @brief Applies the FPS setting to the timer interval.
     * @param fps: Desired frames per second.
     */
    void ApplyFPS(int fps);

    QTimer*          animationTimer;    // Timer controlling frame updates.
    QGraphicsView*   view;              // View for rendering the sprite animation.
    Sprite*          spriteModel;       // Reference to the sprite being animated.

    int  currentFrameIndex;             // Index of the current animation frame.
    bool isPlaying;                     // Flag indicating whether animation is playing.


public:
    /**
     * @brief Constructor: for AnimationPreview.
     * @param sprite: The sprite model to be animated.
     * @param view: The QGraphicsView used for rendering.
     * @param parent: The parent widget.
     *
     * The Constructor for animation preview
     */
    explicit AnimationPreview(Sprite* sprite, QGraphicsView* view, QWidget* parent = nullptr);


    /**
     * @brief Destructor for AnimationPreview.
     */
    ~AnimationPreview();

    /**
     * @brief Checks if the animation is currently playing.
     * @return True if the animation is playing, otherwise false.
     *
     * As stated in the return method checks to see if the animation is playing.
     */
    bool getIsPlaying() const { return isPlaying; }

private slots:

    /**
     * @brief Updates the animation to the next frame.
     *
     * This slot is triggered by the QTimer to step through animation frames.
     */
    void updateAnimationFrame();

public slots:
    /**
     * @brief Toggles between playing and pausing the animation.
     *
     * Toggle on and off the animation
     */
    void togglePlayPause();

    /**
     * @brief Sets the animation speed in frames per second.
     * @param fps: Desired frames per second.
     *
     * Sets the FPS for the animation to play
     */
    void setFPS(int fps);

};

#endif // ANIMATIONPREVIEW_H
