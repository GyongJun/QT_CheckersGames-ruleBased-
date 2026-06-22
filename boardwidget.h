#ifndef BOARDWIDGET_H
#define BOARDWIDGET_H

#include <QWidget>

#include "gameboard.h"
#include <QVector>

class BoardWidget : public QWidget
{
    Q_OBJECT

private:
    GameBoard *gameBoard;
    QVector<Position> highlights;
    QVector<Position> piecesWithCapture;
    bool aiPlayerOn = false;

public:
    int cellSize;

    void setAiPlayerOn(bool);
    void setGameBoard(GameBoard*);
    void setHighlights(QVector<Position>);
    void setPiecesWithCapture(QVector<Position>);
    void clearHighlights();
    void clearPiecesWithCapture();

public:
    explicit BoardWidget(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent*) override;
    void highlight(int row, int col);
    void mousePressEvent(QMouseEvent* ) override;

signals:
    void squareClicked(int row, int col);
};

#endif // BOARDWIDGET_H
