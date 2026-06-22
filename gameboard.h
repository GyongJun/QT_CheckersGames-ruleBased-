#ifndef GAMEBOARD_H
#define GAMEBOARD_H

#include "piece.h"
#include "common.h"
#include <QVector>

class GameBoard
{
private:
    int boardRows = 8, boardColumns = 8;    
    Piece board[8][8];
    Color currentTurn = Color::WHITE;
    QVector<Position> piecesMustMove;
    ContinueState continueState;

public:
    GameBoard();
    void initBoard();
    bool isValidPosition(int row, int col);
    bool canCapture(int row1, int col1, int row2, int col2);
    bool isPossibleMove(int r1, int c1, int r2, int c2);
    bool isPossiblePick(int r, int c); // 선택된 piece 가 현재 가능한 pick 인지 확인
    bool possibleContinueCapture(int r, int c);
    bool isGameOver();
    int executeMove(int r1, int c1, int r2, int c2);

    QString serialize() const;      // 저장용 문자열 생성
    void deserialize(const QString& data); // 저장된 문자열 복원

    ContinueState getContinueState();
    void setContinueState(bool state, int r, int c);

    Piece getPiece(int row, int col);
    void setPiece(int row, int col, Piece);

    void changeCurrentTurn();
    Color getCurrentTurn();

    QVector<Position> getPossibleMoves(int row, int col);
    QVector<Position> getNormalMoves(int row, int col);
    QVector<Position> getKingMoves(int row, int col);
    QVector<Position> getPiecesWithForcedCapture();
    bool canPieceCapture(int r, int c);
};

#endif // GAMEBOARD_H
