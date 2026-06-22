#include "gamecontroller.h"
#include <QMessageBox>
#include <QAbstractButton>
#include <QApplication>
#include <QTimer>
#include <QFile>
#include <QTextStream>
#include <QFileDialog>

GameController::GameController(QObject *parent) : QObject(parent)
{
    board = new GameBoard();
    aiPlayer = new AIPlayer();
    view = new BoardWidget();

    view->setGameBoard(board);
    aiPlayer->setGameBoard(board);

    connect(view, &BoardWidget::squareClicked, this, &GameController::onSquareClicked);
    connect(aiPlayer, &AIPlayer::squareClicked, this, &GameController::onSquareClicked);
}

BoardWidget* GameController::getBoardWidget() {
    return view;
}

void GameController::setVsAIPlayer(bool state) {
    aiPlayerOn = state;
    view->setAiPlayerOn(state);
}

void GameController::onSquareClicked(int row, int col) {
    if (isGameOver)
        return;

    QVector<Position> possibleMoves;
//    board->
//    첫 선택인 경우
    if (selectedPiece.row == -1 && selectedPiece.col == -1) {
//        Piece piece = board->getPiece(row, col);
//        if ((piece.color == board->getCurrentTurn()) && !piece.isEmpty()) {
            if (board->isPossiblePick(row, col)) {
    //            QMessageBox::information(nullptr, "", "Hello");
                selectedPiece.row = row;
                selectedPiece.col = col;
//                QMessageBox::information(nullptr, "", QString("%1, %2").arg(row).arg(col));
                possibleMoves = board->getPossibleMoves(row, col);
                view->setHighlights(possibleMoves);

                if (aiPlayerOn) {
    //                aiPlayer 인 경우 어디로 갈지 결정
                    if (board->getCurrentTurn() == Color::BLACK) {
                        QTimer::singleShot(1000, this, [this, row, col]() {
                            aiPlayer->makeDecisionTo(row, col);
                        });

                    }
                }
            }
//        }
    }

//    이미 선택이 있는 경우
    else {
        Piece piece = board->getPiece(row, col);
        if (piece.isEmpty()) {
            possibleMoves = board->getPossibleMoves(row , col);

            if (board->isPossibleMove(selectedPiece.row, selectedPiece.col, row, col)) {
                turnCount++;

                Color currentTurn = board->getCurrentTurn();
                QString moveInfo = QString("Turn %1: %2 moved from (%3,%4) to (%5,%6)")
                        .arg(turnCount)
                        .arg(currentTurn == Color::WHITE? "WHITE" : "BLACK")
                        .arg(selectedPiece.row).arg(selectedPiece.col)
                        .arg(row).arg(col);
                bool captured = false; // moveInfo 기록을 위해서

                if (board->getPiecesWithForcedCapture().length() > 0) {
                    captured = true;
                    board->executeMove(selectedPiece.row, selectedPiece.col, row, col);
                    if (!board->possibleContinueCapture(row, col))
                        board->changeCurrentTurn();
                    else board->setContinueState(true, row, col);
                }
                else {
                    board->executeMove(selectedPiece.row, selectedPiece.col, row, col);
                    board->changeCurrentTurn();
                }

                if (captured) {
                    moveInfo += QString(" captured %1 piece.").arg(currentTurn == Color::WHITE? "BLACK" : "WHITE");
                }
//                board->executeMove(selectedPiece.row, selectedPiece.col, row, col);
//                board->changeCurrentTurn();
                QVector<Position> piecesWithForcedCapture = board->getPiecesWithForcedCapture();
                view->setPiecesWithCapture(piecesWithForcedCapture);
                logMove(moveInfo);
            }
        }

        view->clearHighlights();
        view->update();
        selectedPiece.row = -1;
        selectedPiece.col = -1;
//        QMessageBox::information(nullptr, "", "White is completed.");
        if (board->isGameOver()) {
            isGameOver = true;
            Color winner = (board->getCurrentTurn() == Color::WHITE)? Color::BLACK : Color::WHITE;

            QMessageBox msgBox;
            msgBox.setWindowTitle("Game Over");
            msgBox.setText((winner == Color::BLACK)? "Black wins" : "White wins");
            msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
            msgBox.button(QMessageBox::Yes)->setText("New Game");
            msgBox.button(QMessageBox::No)->setText("Exit");

            if (msgBox.exec() == QMessageBox::Yes) {
                restartGame();
            } else {
                QApplication::quit();
            }
        }

        if (aiPlayerOn) {
//        aiPlayer 의 차례인 경우 어느점에서 시작할지 결정
            if (board->getCurrentTurn() == Color::BLACK) {
    //            QMessageBox::information(nullptr, "", "Black");
                aiPlayer->makeDecisionFrom();
            }
        }
    }
}

void GameController::logMove(const QString &moveInfo) {
    if (!logFile.isOpen()) {
        logFile.setFileName("game_log.txt");
        logFile.open(QIODevice::Append | QIODevice::Text);
    }

    QTextStream stream(&logFile);
    stream << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss")
           << " " << moveInfo << "\n";
    stream.flush();
}

void GameController::restartGame() {
    board->initBoard();

    if (board->getCurrentTurn() == Color::WHITE)
        board->changeCurrentTurn();

    isGameOver = false;
    selectedPiece = Position(-1, -1);

    view->clearHighlights();
    view->clearPiecesWithCapture();
    view->update();
}

void GameController::saveGame(const QString& filename) {
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(nullptr, "Error", "Cannot save file!");
        return;
    }

    QTextStream stream(&file);

    // 1. 게임 모드 저장 (1인용/2인용)
    stream << (aiPlayerOn ? "1\n" : "2\n");

    // 2. 선택된 말 위치 저장
    stream << selectedPiece.row << " " << selectedPiece.col << "\n";

    // 3. 보드 상태 저장 (GameBoard가 처리)
    stream << board->serialize();

    // 4. 게임 종료 여부 저장
    stream << (isGameOver ? "1\n" : "0\n");

    file.close();
    QMessageBox::information(nullptr, "Saved", "Game saved successfully!");
}

void GameController::loadGame(const QString& filename) {
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(nullptr, "Error", "Cannot load file!");
        return;
    }

    QTextStream stream(&file);

    // 1. 게임 모드 읽기
    QString modeLine = stream.readLine();
    aiPlayerOn = (modeLine.trimmed() == "1");

    // 2. 선택된 말 위치 읽기
    QString selectedLine = stream.readLine();
    QStringList pos = selectedLine.split(' ');
    if (pos.size() == 2) {
        selectedPiece.row = pos[0].toInt();
        selectedPiece.col = pos[1].toInt();
    }

    // 3. 보드 상태 읽기 (나머지 전체)
    QString boardData = stream.readAll();
    board->deserialize(boardData);

    // 4. 게임 종료 여부 읽기 (마지막 줄)
    QStringList lines = boardData.split('\n', Qt::SkipEmptyParts);
    if (!lines.isEmpty()) {
        isGameOver = lines.last().trimmed() == "1";
    }

    file.close();
    view->update();  // 화면 갱신
    QMessageBox::information(nullptr, "Loaded", "Game loaded successfully!");
}

GameController::~GameController(){
    delete board;
}
