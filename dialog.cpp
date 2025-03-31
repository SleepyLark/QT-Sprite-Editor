#include "dialog.h"
#include "ui_dialog.h"

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog)
{
    ui->setupUi(this);
}

Dialog::~Dialog()
{
    delete ui;
}

int Dialog::getHeight() const{
    return ui->heightSpinBox->value();
}

int Dialog::getWidth() const{
    return ui->widthSpinBox->value();
}

QString Dialog::getName() const{
    return ui->projectName->text();
}
