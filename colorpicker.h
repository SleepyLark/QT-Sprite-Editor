#ifndef COLORPICKER_H
#define COLORPICKER_H

#include <QWidget>
#include <QColor>
#include <QPushButton>
#include <QLabel>

class ColorPicker : public QWidget
{
    Q_OBJECT

public:
    explicit ColorPicker(QWidget *parent = nullptr);
    QColor getCurrentColor() const;

signals:
    void colorChanged(const QColor &newColor);

private slots:
    void openColorDialog();

private:
    QColor currentColor;
    QPushButton *colorButton;
    QLabel *colorDisplay;
};

#endif // COLORPICKER_H
