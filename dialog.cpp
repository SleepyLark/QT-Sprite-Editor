#include "dialog.h"
#include "ui_dialog.h"

Dialog::Dialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::Dialog)
{
    ui->setupUi(this);

    connect(ui->buttonBox, &QDialogButtonBox::accepted, this, &Dialog::sendFileName);
    connect(ui->buttonBox, &QDialogButtonBox::rejected, this, &Dialog::reject);
}

Dialog::~Dialog()
{
    delete ui;
}

void Dialog::sendFileName(){
    QString fileName = ui->textEdit->toPlainText();
    emit fileNameSent(fileName);
    close();
}
