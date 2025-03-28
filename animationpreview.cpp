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
AnimationPreview::AnimationPreview(Sprite* sprite, QWidget* parent)
    : QWidget(parent), animationTimer(new QTimer(this)), spriteModel(sprite), currentFrameIndex(0), isPlaying(false)
 {
    //connect signals and slots
     setupConnections();

     //validatea nd apply the FPS from the slider
     ApplyFPS(fpsSlider->value());
 }

 /**
 * @brief Destructor.
 *
 * Child objects (UI and timers) are automatically deleted by Qt's parent-child mechanism,
 *  so nothing needs to be added here.
 */
 AnimationPreview::~AnimationPreview()
 {
 }

 /**
 * @brief Connects UI signals to their respective slots.
 *
 * This method sets up the interactive behavior of the widget.
 */
 void AnimationPreview::setupConnections()
 {
     // Connect play/pause button clicks to the handler.
     connect(playPauseButton, &QPushButton::clicked, this, &AnimationPreview::onPlayPauseButtonClicked);
     // Connect FPS slider changes to the FPS adjustment slot.
     connect(fpsSlider, &QSlider::valueChanged, this, &AnimationPreview::onFPSValueChanged);
     // Connect easing type changes to the easing handler.
     connect(easingComboBox, &QComboBox::currentTextChanged, this, &AnimationPreview::onEasingTypeChanged);
     // Connect the timer to update the animation frame at regular intervals.
     connect(animationTimer, &QTimer::timeout, this, &AnimationPreview::updateAnimationFrame);
 }

 /**
 * @brief Validates the FPS value and sets the timer interval.
 * @param fps The FPS value to validate.
 *
 * Ensures that the FPS is between 1 and 60. Calculates the corresponding interval in milliseconds.
 */
 void AnimationPreview::ApplyFPS(int fps)
 {
     // Input validation: ensure FPS is within valid bounds.
     if (fps < 1 || fps > 60) {
         qWarning() << "FPS value" << fps << "is out of range. Resetting to default (10).";
         fps = 10;
         fpsSlider->setValue(fps);
     }
     // Calculate the interval (in milliseconds).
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
         // Verify that there are frames to animate.
         if (spriteModel && !spriteModel->getAllFrames().empty()) {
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
 * @param fpsValue The new FPS value.
 */
 void AnimationPreview::onFPSValueChanged(int fpsValue)
 {
    ApplyFPS(fpsValue);
 }

 /**
 * @brief Slot to handle changes in the easing type selection.
 * @param easingType The newly selected easing type.
 *
 * Currently, this slot logs the selected easing type. In a full implementation, this value
 * would be used to adjust the interpolation between frames.
 */
 void AnimationPreview::onEasingTypeChanged(const QString& easingType)
 {
     qDebug() << "Easing type selected:" << easingType;
 }

 /**
 * @brief Updates the animation frame displayed in the preview.
 *
 * This slot is called by the timer. It validates the sprite model and frame index,
 * retrieves the current frame's image, converts it to a QPixmap, and displays it.
 */
 void AnimationPreview::updateAnimationFrame()
 {
     // Validate the Sprite model.
     if (!spriteModel) {
         qWarning() << "No sprite model available.";
         return;
     }

     // Retrieve all frames from the sprite model.
     std::vector<Frame> frames = spriteModel->getAllFrames();
     if (frames.empty()) {
         qWarning() << "Sprite model contains no frames.";
         return;
     }

     // Ensure current frame index is within valid bounds.
     if (currentFrameIndex < 0 || currentFrameIndex >= static_cast<int>(frames.size()))
         currentFrameIndex = 0;

     // Retrieve the current frame.
     Frame currentFrame = frames.at(currentFrameIndex);
     QImage frameImage = currentFrame.getImage();
     if (frameImage.isNull()) {
         qWarning() << "The current frame's image is null.";
         return;
     }

     // Convert the QImage to a QPixmap for display.
     QPixmap pixmap = QPixmap::fromImage(frameImage);
     previewDisplay->setPixmap(pixmap.scaled(previewDisplay->size(),
                                               Qt::KeepAspectRatio,
                                               Qt::SmoothTransformation));

     // Move to the next frame (looping back to the beginning if necessary).
     currentFrameIndex = (currentFrameIndex + 1) % frames.size();
 }

