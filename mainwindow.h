#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMessageBox>
#include "trem.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();


public slots:
    void updateInterface(int,int,int);

    void init();

    void onAboutToQuit();

private slots:
    void on_horizontalSlider1_valueChanged(int value);

    void on_horizontalSlider2_valueChanged(int value);

    void on_horizontalSlider3_valueChanged(int value);

    void on_horizontalSlider4_valueChanged(int value);

    void on_horizontalSlider5_valueChanged(int value);

    void on_horizontalSlider6_valueChanged(int value);

private:
    Ui::MainWindow *ui;

    //TREM's
    Trem *trem1; // Verde
    Trem *trem2; // Vermelho
    Trem *trem3; // Azul
    Trem *trem4; // Laranja
    Trem *trem5; // Ciano
    Trem *trem6; // Roxo
};

#endif // MAINWINDOW_H
