#include "animationpreview.h"
#include "sprite.h"
#include "frame.h"

#include <QTimer>
#include <QSlider>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPixmap>
#include <QImage>
#include <QDebug>

/**
 * @brief Constructs the AnimationPreview widget.
 * @param sprite Pointer to the Sprite model that holds the animation frames.
 * @param parent Optional parent widget.
 */
AnimationPreview::AnimationPreview(Sprite* sprite, QWidget* parent)
    : QWidget(parent),
    animationTimer(new QTimer(this)),
    spriteModel(sprite),
    currentFrameIndex(0),
    isPlaying(false)
{
    // Setup signal-slot connections.
    setupConnections();

    // Validate and apply the FPS value from the slider.
    ApplyFPS(fpsSlider->value());
}

/**
 * @brief Destructor.
 *
 * Child objects (UI elements and timers) are automatically deleted by Qt's parent-child mechanism.
 */
AnimationPreview::~AnimationPreview()
{
}

/**
 * @brief Connects UI signals to their respective slots.
 */
void AnimationPreview::setupConnections()
{
    // Connect play/pause button clicks to the handler.
    connect(playPauseButton, &QPushButton::clicked, this, &AnimationPreview::onPlayPauseButtonClicked);
    // Connect FPS slider value changes to the corresponding slot.
    connect(fpsSlider, &QSlider::valueChanged, this, &AnimationPreview::onFPSValueChanged);
    // Connect the timer's timeout signal to update the animation frame.
    connect(animationTimer, &QTimer::timeout, this, &AnimationPreview::updateAnimationFrame);
}

/**
 * @brief Validates the FPS value and sets the timer interval accordingly.
 * @param fps The FPS value to validate.
 */
void AnimationPreview::ApplyFPS(int fps)
{
    // Input validation: ensure FPS is within valid bounds.
    if (fps < 1 || fps > 60) {
        qWarning() << "FPS value" << fps << "is out of range. Resetting to default (10).";
        fps = 10;
        fpsSlider->setValue(fps);
    }
    // Calculate the interval in milliseconds.
    int interval = 1000 / fps;
    animationTimer->setInterval(interval);
}

/**
 * @brief Slot to handle play/pause button clicks.
 *
 * Starts or stops the animation timer and updates the button text accordingly.
 */
void AnimationPreview::onPlayPauseButtonClicked()
{
    if (isPlaying) {
        animationTimer->stop();
        isPlaying = false;
        playPauseButton->setText("Play");
    } else {
        // Use pointer syntax to check if the frames container is not empty.
        if (spriteModel && !spriteModel->getAllFrames()->empty()) {
            isPlaying = true;
            playPauseButton->setText("Pause");
            animationTimer->start();
        } else {
            qWarning() << "Animation cannot start: No frames available in the sprite model.";
        }
    }
}

/**
 * @brief Slot to update the FPS when the slider value changes.
 * @param fpsValue The new frames-per-second value.
 */
void AnimationPreview::onFPSValueChanged(int fpsValue)
{
    ApplyFPS(fpsValue);
}


/**
 * @brief Updates the animation frame displayed in the preview.
 *
 * Validates the sprite model and frame index, retrieves the current frame's image,
 * converts it to a QPixmap, and displays it.
 */
void AnimationPreview::updateAnimationFrame()
{
    if (!spriteModel) {
        qWarning() << "No sprite model available.";
        return;
    }

    // Retrieve pointer to the vector of frames.
    std::vector<Frame*>* frames = spriteModel->getAllFrames();
    if (frames->empty()) {
        qWarning() << "Sprite model contains no frames.";
        return;
    }

    // Ensure the current frame index is within valid bounds.
    if (currentFrameIndex < 0 || currentFrameIndex >= static_cast<int>(frames->size()))
        currentFrameIndex = 0;

    // Retrieve the current frame.
    Frame* currentFrame = frames->at(currentFrameIndex);
    QImage frameImage = currentFrame->getImage();
    if (frameImage.isNull()) {
        qWarning() << "The current frame's image is null.";
        return;
    }

    // Convert the QImage to a QPixmap for display.
    QPixmap pixmap = QPixmap::fromImage(frameImage);
    previewDisplay->setPixmap(pixmap.scaled(previewDisplay->size(),
                                            Qt::KeepAspectRatio,
                                            Qt::SmoothTransformation));

    // Move to the next frame (looping back if necessary).
    currentFrameIndex = (currentFrameIndex + 1) % frames->size();
}
