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

    /**
     * @brief getDimensions: Gets the desired dimensions for a new sprite.
     * @return The desired dimensions.
     */
    int getDimensions() const;

    /**
     * @brief getName: Gets name for new project
     * @return The desired name.
     */
    QString getName() const;

private:
    Ui::Dialog *ui;
};

#endif // DIALOG_H
