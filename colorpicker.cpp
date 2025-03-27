#include "colorpicker.h"
#include <QColorDialog>
#include <QHBoxLayout>

ColorPicker::ColorPicker(QWidget *parent)
    : QWidget(parent), currentColor(Qt::black)
{
    QHBoxLayout *layout = new QHBoxLayout(this);

    colorButton = new QPushButton("Pick Color", this);
    connect(colorButton, &QPushButton::clicked, this, &ColorPicker::openColorDialog);

    colorDisplay = new QLabel(this);
    colorDisplay->setFixedSize(30, 30);
    colorDisplay->setStyleSheet("background-color: black;");

    layout->addWidget(colorButton);
    layout->addWidget(colorDisplay);
    setLayout(layout);
}

QColor ColorPicker::getCurrentColor() const
{
    return currentColor;
}

void ColorPicker::openColorDialog()
{
    QColor chosenColor = QColorDialog::getColor(currentColor, this, "Select Color");
    if (chosenColor.isValid()) {
        currentColor = chosenColor;
        colorDisplay->setStyleSheet("background-color: " + currentColor.name() + ";");
        emit colorChanged(currentColor);
    }
}
