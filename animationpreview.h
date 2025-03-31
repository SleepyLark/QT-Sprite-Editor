#ifndef ANIMATIONPREVIEW_H
#define ANIMATIONPREVIEW_H

#include <QWidget>
#include <vector>
#include <QGraphicsView>
#include <QGraphicsScene>

class QTimer;
class Sprite;

class AnimationPreview : public QWidget
{
    Q_OBJECT

public:
    explicit AnimationPreview(Sprite* sprite, QGraphicsView* view, QWidget* parent = nullptr);
    ~AnimationPreview();
    bool getIsPlaying() const { return isPlaying; }

public slots:
    void togglePlayPause();
    void setFPS(int fps);

private slots:
    void updateAnimationFrame();

private:
    // Helper function for setting FPS (kept private)
    void ApplyFPS(int fps);

    QTimer*          animationTimer;
    QGraphicsView*   view;
    Sprite*          spriteModel;

    int  currentFrameIndex;
    bool isPlaying;
};

#endif // ANIMATIONPREVIEW_H
