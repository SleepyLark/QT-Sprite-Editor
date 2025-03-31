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
     * @brief getHeight: Gets the desired height for a new sprite.
     * @return The desired height.
     */
    int getHeight() const;

    /**
     * @brief getWidth: Gets the desired width for a new sprite.
     * @return  The desired width.
     */
    int getWidth() const;

    /**
     * @brief getName: Gets name for new project
     * @return The desired name.
     */
    QString getName() const;

private:
    Ui::Dialog *ui;
};

#endif // DIALOG_H
