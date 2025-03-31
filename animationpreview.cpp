/**
 * Written By John Pendergast
 * Last Modified March 31st 2025
 *
 * Reviewed by
 */

#include "animationpreview.h"
#include "sprite.h"
#include "frame.h"

#include <QTimer>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QPixmap>
#include <QImage>
#include <QDebug>

AnimationPreview::AnimationPreview(Sprite* sprite, QGraphicsView* view, QWidget* parent)
    : QWidget(parent),
    animationTimer(new QTimer(this)),
    view(view),
    spriteModel(sprite),
    currentFrameIndex(0),
    isPlaying(false)
{
    // Connect the timer's timeout to updateAnimationFrame.
    connect(animationTimer, &QTimer::timeout, this, &AnimationPreview::updateAnimationFrame);

    // Default FPS
    setFPS(10);
}

AnimationPreview::~AnimationPreview()
{
}

void AnimationPreview::togglePlayPause()
{
    if (isPlaying) {
        animationTimer->stop();
        isPlaying = false;
        qDebug() << "Animation paused.";
    } else {
        if (spriteModel && !spriteModel->getAllFrames()->empty()) {
            isPlaying = true;
            animationTimer->start();
            qDebug() << "Animation started. Timer interval:" << animationTimer->interval() << "ms";
        } else {
            qWarning() << "Animation cannot start: No frames available in the sprite model.";
        }
    }
}

void AnimationPreview::setFPS(int fps)
{
    ApplyFPS(fps);
}

void AnimationPreview::ApplyFPS(int fps)
{
    if (fps < 1 || fps > 60) {
        qWarning() << "FPS value" << fps << "is out of range. Resetting to default (10).";
        fps = 10;
    }
    int interval = 1000 / fps;
    animationTimer->setInterval(interval);
}

void AnimationPreview::updateAnimationFrame()
{
    if (!spriteModel) {
        qWarning() << "No sprite model available.";
        return;
    }

    std::vector<Frame*>* frames = spriteModel->getAllFrames();
    if (frames->empty()) {
        qWarning() << "Sprite model contains no frames.";
        return;
    }

    if (currentFrameIndex < 0 || currentFrameIndex >= static_cast<int>(frames->size()))
        currentFrameIndex = 0;

    Frame* currentFrame = frames->at(currentFrameIndex);
    QImage frameImage = currentFrame->getImage();
    if (frameImage.isNull()) {
        qWarning() << "The current frame's image is null.";
        return;
    }

    QPixmap pixmap = QPixmap::fromImage(frameImage);

    // Ensure the QGraphicsView has a scene.
    if (!view->scene())
        view->setScene(new QGraphicsScene(this));

    QGraphicsScene* scene = view->scene();
    scene->clear();

    // Scale pixmap based on the viewport size.
    QPixmap scaledPixmap = pixmap.scaled(view->viewport()->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
    scene->addPixmap(scaledPixmap);
    scene->setSceneRect(scaledPixmap.rect());

    qDebug() << "Displayed frame:" << currentFrameIndex
             << "Scaled pixmap size:" << scaledPixmap.size();

    currentFrameIndex = (currentFrameIndex + 1) % frames->size();
}
