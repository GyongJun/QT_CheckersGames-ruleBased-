#include <QVector>
#include <QRandomGenerator>
#include <QMessageBox>
#include <QDebug>
#include <QTimer>
#include "aiplayer.h"

AIPlayer::AIPlayer(QObject *parent) : QObject(parent)
{

}

void AIPlayer::setGameBoard(GameBoard* board) {
    gameBoard = board;
}

void AIPlayer::makeDecisionFrom() {
//    QMessageBox::information(nullptr, "", "Entered");
    QVector<Position> picks = gameBoard->getPiecesWithForcedCapture();
    int randomIndex;
    Position position;

//    QString str((gameBoard->getCurrentTurn() == Color::BLACK)? "Black" : "White");
//    qDebug() << str;

    if (picks.length()) {
        randomIndex = QRandomGenerator::global()->bounded(picks.length());
    }
    else {
//        QMessageBox::information(nullptr, "", "");
        picks = getPossiblePick();
        randomIndex = QRandomGenerator::global()->bounded(picks.length());
    }
    position = picks[randomIndex];
    int r = position.row;
    int c = position.col;
    emit squareClicked(r, c);
}

void AIPlayer::makeDecisionTo(int r, int c) {
    QVector<Position> moves = gameBoard->getPossibleMoves(r, c);
    int randomIndex = QRandomGenerator::global()->bounded(moves.length());
    Position position = moves[randomIndex];
    emit squareClicked(position.row, position.col);
}

QVector<Position> AIPlayer::getPossiblePick() {
    QVector<Position> possibleStarts;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j ++) {
            if (gameBoard->isPossiblePick(i, j))
                possibleStarts.push_back(Position(i, j));
        }
    }
    return possibleStarts;
}
