#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>

using std::string;

namespace Ui {
class Dialog;
}

class Dialog : public QDialog
{
    Q_OBJECT

public:
    explicit Dialog(QWidget *parent = nullptr);
    ~Dialog();

private:
    Ui::Dialog *ui;

signals:
    string fileNameSent(const QString& fileName);

private slots:
    void sendFileName();
};

#endif // DIALOG_H
