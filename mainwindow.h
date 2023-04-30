#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "KISS_interface.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    KISS* aKISS;
    Ui::MainWindow *ui;

public slots:
    void New_KISS_frame(QByteArray* QBA);

private:



};
#endif // MAINWINDOW_H
