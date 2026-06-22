#include "boardwidget.h"
#include <QMessageBox>
#include <QPainter>
#include <QMouseEvent>

BoardWidget::BoardWidget(QWidget *parent) : QWidget(parent)
{
    setFixedSize(600, 600);
//    setMaximumSize(600, 600);
}

void BoardWidget::setGameBoard(GameBoard *board){
    gameBoard = board;
    gameBoard->initBoard();
    update();
}

void BoardWidget::setHighlights(QVector<Position> pieces) {
    highlights = pieces;
//    QMessageBox::information(nullptr, "", QString("%1 %2").arg(highlights[0].row).arg(highlights[1].col));
    update();
}

void BoardWidget::clearHighlights() {
    highlights.clear();
}

void BoardWidget::setPiecesWithCapture(QVector<Position> pieces) {
    piecesWithCapture = pieces;
    update();
}

void BoardWidget::clearPiecesWithCapture() {
    piecesWithCapture.clear();
}


void BoardWidget::paintEvent(QPaintEvent*) {
    QPainter painter(this);

    this->cellSize = qMin(width(), height()) / 8;

    for (int i = 0; i < 8; i ++) {
        for (int j = 0; j < 8; j++) {
            QRect rect(j * cellSize, i * cellSize, cellSize, cellSize);

//            격자판 그리기
            bool isDark = (i + j) % 2 == 1;
            painter.fillRect(rect, isDark? QColor(139, 69, 19) : QColor(255, 206, 158));
        }
    }

    // piecesWithForcedCapture 표시
    for (auto piece : piecesWithCapture) {
        QRect rect(piece.col * cellSize, piece.row * cellSize, cellSize, cellSize);
        painter.fillRect(rect, QColor(84, 191, 52));
    }

    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++) {
            QRect rect(j * cellSize, i * cellSize, cellSize, cellSize);
            //          말 그리기
            Piece piece = gameBoard->getPiece(i, j);
            if (!piece.isEmpty()) {
                QColor color = (piece.color == Color::BLACK)? Qt::black : Qt::white;
                painter.setBrush(color);
                painter.drawEllipse(rect.adjusted(4, 4, -4 , -4));
            }

            QPen previous = painter.pen();
            //            왕 표시
            if (piece.type == Type::KING) {
                painter.setPen(Qt::red);
                painter.drawText(rect, Qt::AlignCenter, "K");
            }
            painter.setPen(previous);
        }

    if (!highlights.empty()) {
        for(auto position : highlights) {
            QRect rect(cellSize * position.col, cellSize * position.row, cellSize, cellSize);
            QColor color(84, 191, 52, 220);
            painter.setPen(Qt::NoPen);
            painter.setBrush(color);
            painter.drawEllipse(rect.adjusted(4, 4, -4, -4));
//            painter.drawEllipse()
//            painter.fillRect(QRect(cellSize * position.col, cellSize * position.row, cellSize, cellSize), QColor(117, 250, 97));

        }
    }
}

void BoardWidget::setAiPlayerOn(bool state) {
    aiPlayerOn = state;
}

void BoardWidget::mousePressEvent(QMouseEvent* event) {

//    aiPlayer 인 경우 마우스픽이 불가능하게
    if (aiPlayerOn && gameBoard->getCurrentTurn() != Color::WHITE)
        return;
    QPoint pos = event->pos();
    int row = pos.y() / cellSize;
    int col = pos.x() / cellSize;


    emit squareClicked(row, col);
}
