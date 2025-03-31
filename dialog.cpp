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

int Dialog::getDimensions() const{
    return ui->dimensionSpinBox->value();
}

QString Dialog::getName() const{
    return ui->projectName->text();
}
