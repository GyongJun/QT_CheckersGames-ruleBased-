#include "mainwindow.h"

#include <QMenuBar>
#include <QFileDialog>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setFixedSize(600, 630);
    controller = new GameController(this);
    setCentralWidget(controller->getBoardWidget());

    QMenuBar* menuBar = new QMenuBar(this);
    setMenuBar(menuBar);

    QMenu* gameMenu = menuBar->addMenu("&Game");

    QAction* action2Player = gameMenu->addAction("&2 Players (Human vs Human)");
    QAction* action1Player = gameMenu->addAction("&1 Player (vs Computer)");
    QAction* actionRestart = gameMenu->addAction("&Restart");
    gameMenu->addSeparator();
    QAction* actionExit = gameMenu->addAction("E&xit");

    // ========== 시그널-슬롯 연결 ==========
    connect(action2Player, &QAction::triggered, this, &MainWindow::startTwoPlayerGame);
    connect(action1Player, &QAction::triggered, this, &MainWindow::startOnePlayerGame);
    connect(actionRestart, &QAction::triggered, this, &MainWindow::restartGame);
    connect(actionExit, &QAction::triggered, this, &QWidget::close);



    QMenu* fileMenu = menuBar->addMenu("&File");

    QAction* actionSave = fileMenu->addAction("&Save Game");
    QAction* actionLoad = fileMenu->addAction("&Load Game");
    fileMenu->addSeparator();

    connect(actionSave, &QAction::triggered, this, &MainWindow::saveGame);
    connect(actionLoad, &QAction::triggered, this, &MainWindow::loadGame);
}

void MainWindow::startTwoPlayerGame() {
    delete controller;
    controller = new GameController(this);
    controller->setVsAIPlayer(false);
    setCentralWidget(controller->getBoardWidget());
}

void MainWindow::startOnePlayerGame() {
    delete controller;
    controller = new GameController(this);
    controller->setVsAIPlayer(true);
    setCentralWidget(controller->getBoardWidget());
}

void MainWindow::restartGame() {
    if (controller) {
        controller->restartGame();
    }
}

void MainWindow::saveGame() {
    if (!controller) return;

    QString filename = QFileDialog::getSaveFileName(
        this, "Save Game", "", "Text Files (*.txt)");

    if (!filename.isEmpty()) {
        controller->saveGame(filename);
    }
}

void MainWindow::loadGame() {
    QString filename = QFileDialog::getOpenFileName(
        this, "Load Game", "", "Text Files (*.txt)");

    if (!filename.isEmpty()) {
        // 기존 컨트롤러 삭제
        delete controller;

        // 새 컨트롤러 생성
        controller = new GameController(this);
        controller->loadGame(filename);
        setCentralWidget(controller->getBoardWidget());
    }
}



MainWindow::~MainWindow() {
    delete controller;
}

