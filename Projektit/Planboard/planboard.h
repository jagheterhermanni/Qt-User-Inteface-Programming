#ifndef PLANBOARD_H
#define PLANBOARD_H

#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class planboard;
}
QT_END_NAMESPACE

class planboard : public QMainWindow
{
    Q_OBJECT

public:
    explicit planboard(QWidget *parent = nullptr);
    ~planboard() override;

private:
    Ui::planboard *ui;
};
#endif // PLANBOARD_H
