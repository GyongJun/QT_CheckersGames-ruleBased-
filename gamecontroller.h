#ifndef GAMECONTROLLER_H
#define GAMECONTROLLER_H

#include <QObject>
#include <QFile>
#include <QTextStream>
#include <QDateTime>

#include "gameboard.h"
#include "boardwidget.h"
#include "aiplayer.h"

class GameController : public QObject
{
    Q_OBJECT
public:
    explicit GameController(QObject *parent = nullptr);
    ~GameController();

private:
    QFile logFile;
    int turnCount = 0;
    int whiteCaptures = 0;
    int blackCaptures = 0;
    bool isGameOver = false;
    bool aiPlayerOn = false;

    void logMove(const QString& moveInfo);
    void logGameOver();

    GameBoard* board;
    BoardWidget *view;
    AIPlayer *aiPlayer;
    Position selectedPiece;

public:
    BoardWidget* getBoardWidget();
    void setVsAIPlayer(bool);

    void restartGame();
    void saveGame(const QString& filename);
    void loadGame(const QString& filename);

public slots:
    void onSquareClicked(int row, int col);

signals:

};

#endif // GAMECONTROLLER_H
