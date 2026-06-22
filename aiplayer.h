#ifndef AIPLAYER_H
#define AIPLAYER_H

#include <QObject>

#include "gameboard.h"

class AIPlayer : public QObject
{
    Q_OBJECT

private:
    GameBoard* gameBoard;

public:
    explicit AIPlayer(QObject *parent = nullptr);

    void setGameBoard(GameBoard*);
    void makeDecisionFrom();
    void makeDecisionTo(int r, int c);

    QVector<Position> getPossiblePick();

signals:
    void squareClicked(int r, int c);
};

#endif // AIPLAYER_H
