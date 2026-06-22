#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "gamecontroller.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

private:
    GameController *controller;

public:
    MainWindow(QWidget *parent = nullptr);

    void startTwoPlayerGame();
    void startOnePlayerGame();
    void restartGame();
    void saveGame();
    void loadGame();

    ~MainWindow();
};
#endif // MAINWINDOW_H
