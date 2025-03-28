#ifndef ANIMATIONPREVIEW_H
#define ANIMATIONPREVIEW_H


#include <QWidget>
#include <vector>

// Forward declarations for Qt widgets used by this widget.
class QTimer;
class QSlider;
class QComboBox;
class QPushButton;
class QLabel;
class QVBoxLayout;
class QHBoxLayout;

// Forward declaration for the Sprite model class that holds the frames.
class Sprite;

/**
 * @class AnimationPreview
 * @brief A widget that previews the animation of a sprite.
 *
 * This widget displays an animation by looping through a vector of frames from a Sprite model.
 * It features a play/pause button, an FPS slider for controlling the animation speed, and a drop-down
 * menu for selecting different animation types (e.g., Linear, Ease In, Ease Out, Ease In-Out).
 *
 */
class AnimationPreview : public QWidget
{
    Q_OBJECT

public:
    /**
     * @brief Constructs the AnimationPreview widget.
     * @param sprite Pointer to the Sprite model that holds the animation frames.
     * @param parent Optional parent widget.
     */
    explicit AnimationPreview(Sprite* sprite, QWidget* parent = nullptr);

    /**
     * @brief Destructor.
     */
    ~AnimationPreview();

private slots:
    /**
     * @brief Updates the current animation frame and refreshes the display.
     * This slot is connected to the timer's timeout signal.
     */
    void updateAnimationFrame();

    /**
     * @brief Handles play/pause toggling.
     * Connected to the play/pause button's clicked signal.
     */
    void onPlayPauseButtonClicked();

    /**
     * @brief Adjusts the animation speed when the FPS slider value changes.
     * @param fpsValue The new frames-per-second value.
     */
    void onFPSValueChanged(int fpsValue);

    /**
     * @brief Processes changes in the easing type selection.
     * @param easingType The newly selected easing type.
     */
    void onEasingTypeChanged(const QString& easingType);

private:

    /**
     * @brief Sets up signal-slot connections for interactivity.
     */
    void setupConnections();

    /**
     * @brief Validates the FPS value and updates the timer interval accordingly.
     * @param fps The FPS value to validate.
     */
    void ApplyFPS(int fps);

    // UI components
    QTimer*      animationTimer;    ///< Timer for driving frame updates.
    QLabel*      previewDisplay;    ///< Displays the current frame image.
    QSlider*     fpsSlider;         ///< Slider for adjusting frames per second.
    QComboBox*   easingComboBox;    ///< Drop-down for selecting easing type.
    QPushButton* playPauseButton;   ///< Button to toggle play/pause state.

    // Data model
    Sprite* spriteModel;           ///< Pointer to the Sprite model holding frames.

    // Animation state
    int  currentFrameIndex;        ///< Index of the frame currently being displayed.
    bool isPlaying;                ///< True if the animation is currently running.
};

#endif // ANIMATIONPREVIEW_H
