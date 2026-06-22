#include "gameboard.h"
#include <QMessageBox>
#include <qmath.h>
#include <QDebug>

GameBoard::GameBoard()
{
}

void GameBoard::initBoard() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 8; j++) {
            if ((i + j) % 2)
                board[i][j] = Piece(Color::NONE);
            else
                board[i][j] = Piece(Color::BLACK);
        }
    }

    for (int i = 3; i < 5; i++) {
        for (int j = 0; j < 8; j++)
            board[i][j] = Piece(Color::NONE);
    }

    for (int i = 5; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if ((i + j) % 2)
                board[i][j] = Piece(Color::NONE);
            else
                board[i][j] = Piece(Color::WHITE);
        }
    }
}

Piece GameBoard::getPiece(int row, int col) {
    return board[row][col];
}

void GameBoard::setPiece(int row, int col, Piece piece) {
    board[row][col] = piece;
}

//현재 움직여야 하는 말의 색갈 얻기/대입

void GameBoard::changeCurrentTurn() {
    if (currentTurn == Color::WHITE) {
        currentTurn = Color::BLACK;
    }
    else {
        currentTurn = Color::WHITE;
    }
}

Color GameBoard::getCurrentTurn() {
    return this->currentTurn;
}

//움직일수 있는 위치 계산



QVector<Position> GameBoard::getPossibleMoves(int row, int col) {
    QVector<Position> moves;
    QVector<int> dr(4), dc(4);
    Piece currentPiece = board[row][col];

    if (currentPiece.type == Type::NORMAL) {
        moves = getNormalMoves(row, col);
    }

    if (currentPiece.type == Type::KING) {
        moves = getKingMoves(row, col);
    }
    return moves;
}

QVector<Position> GameBoard::getNormalMoves(int row, int col) {
    QVector<Position> moves;
    QVector<Position> captures;
    QVector<int> dr(4), dc(4);
    Piece currentPiece = board[row][col];

    if (currentTurn == Color::WHITE) {
        dr = {-1, -1, 1, 1};
        dc = {1, -1, 1, -1};
    }
    else {
        dr = {1, 1, -1, -1};
        dc = {1, -1, 1, -1};
    }

    for (int i = 0; i < 2; i++) {//        앞방향 이동인경우
        if (!isValidPosition(row + dr[i], col + dc[i]))
            continue;

        Piece newPiece = board[row + dr[i]][col + dc[i]];

//              앞방향이동인경우 같은 색갈이 있는곳으로는 갈수 없으므로
        if (currentPiece.color == newPiece.color)
            continue;

//              앞방향이동인경우 가능한것은 빈칸이던가 다른색갈이여야 하므로
        if(newPiece.isEmpty()) {
            Position temp(row + dr[i], col + dc[i]);
            moves.push_back(temp);
        }
        else {
            int r = row + 2 * dr[i];
            int c = col + 2 * dc[i];
            if (isValidPosition(r, c)) {
                if (board[r][c].isEmpty()) {
                    Position temp(r, c);
                    captures.push_back(temp);
                }
            }
            continue;
        }
    }

   for (int i = 2; i < 4; i++) {
       if (!isValidPosition(row + dr[i], col + dc[i]))
           continue;

       Piece newPiece = board[row + dr[i]][col + dc[i]];
       if (newPiece.isEmpty() || newPiece.color == currentPiece.color)
           continue;

       // 상대 색갈인 경우 capture 가능한지 판단.
       int r = row + 2 * dr[i];
       int c = col + 2 * dc[i];
       if (isValidPosition(r, c)) {
           if (board[r][c].isEmpty()) {
               Position temp(r, c);
               captures.push_back(Position(r, c));
           }
       }
   }

   return captures.length() > 0? captures : moves;
}

QVector<Position> GameBoard::getKingMoves(int row, int col) {
    QVector<Position> moves;
    QVector<Position> captures;
    QVector<int> dr(4), dc(4);
    Piece currentPiece = board[row][col];

    int captureCounter = 0;

    if (currentTurn == Color::WHITE) {
        dr = {-1, -1, 1, 1};
        dc = {1, -1, 1, -1};
    }
    else {
        dr = {1, 1, -1, -1};
        dc = {1, -1, 1, -1};
    }

    for (int i = 0; i < 4; i++) {
        captureCounter = 0;
        for (int j = 1; j <= 7; j++) {
            if (!isValidPosition(row + j * dr[i], col + j * dc[i]))
                break;
            Piece newPiece = board[row + j * dr[i]][col + j * dc[i]];

            if (currentPiece.color == newPiece.color)
                break;

            if (newPiece.isEmpty()) {
                if (!captureCounter) {
                    Position temp(row + j * dr[i], col + j * dc[i]);
                    moves.push_back(temp);
                }
                else {
                    captures.push_back(Position(row + j * dr[i], col + j * dc[i]));
                }
            }
            else {
//                int r = row + (j + 1) * dr[i], c = col + (j + 1) * dc[i];
//                if (isValidPosition(r, c)) {
//                    if (board[r][c].isEmpty()) {
//                        captures.push_back(Position(r, c));
//                        r += dr[i], c += dc[i];
//                        while(isValidPosition(r, c)) {
//                            if (board[r][c].isEmpty()) {
//                                captures.push_back(Position(r, c));
//                            }
//                            else break;
//                            r += dr[i], c += dc[i];
//                        }
//                    }
//                }
                if (!captureCounter)
                    captureCounter++;
                else
                    break;
            }
        }
    }

    return captures.length() > 0? captures : moves;
}

bool GameBoard::isValidPosition(int row, int col) {
    if ((row >= 0 && row < 8) && (col >= 0 && col < 8))
        return true;
    else return false;
}

bool GameBoard::isPossibleMove(int r1, int c1, int r2, int c2) {
    bool result = false;
    QVector<Position> possibleMoves = getPossibleMoves(r1, c1);

    for (auto position : possibleMoves) {
        if (position.row == r2 && position.col == c2) {
            result = true;
            break;
        }
    }
    return result;
}

bool GameBoard::isPossiblePick(int r, int c) {
    Piece piece = board[r][c];
    bool result = false;
    if (piece.color == getCurrentTurn()) {
        if (continueState.state) {
            if (r == continueState.row && c == continueState.col)
                return true;
            else return false;
        }

        QVector<Position> piecesWithForcedCapture = getPiecesWithForcedCapture();
        if (!piecesWithForcedCapture.length()) {
            QVector<Position> moves = getPossibleMoves(r, c);
            if (!moves.length())
                return false;
            return true;
        }

        for (auto position : piecesWithForcedCapture) {
            if (position.col == c && position.row == r) {
                result = true;
                break;
            }
        }
    }
    return result;
}

bool GameBoard::possibleContinueCapture(int r, int c) {
    bool result = false;
    QVector<Position> piecesWithForcedCapture;
    piecesWithForcedCapture = getPiecesWithForcedCapture();
    for (auto position : piecesWithForcedCapture) {
        if (position.col == c && position.row == r) {
            result = true;
            break;
        }
    }
    return result;
}

bool GameBoard::isGameOver() {
    int whiteCount = 0, blackCount = 0;
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            if (board[i][j].color == Color::WHITE)
                whiteCount++;
            else if (board[i][j].color == Color::BLACK)
                blackCount++;
        }
    }
    if (!whiteCount || !blackCount)
        return true;
    else return false;
}

int GameBoard::executeMove(int r1, int c1, int r2, int c2) {
    int dr = (r2 - r1) / abs(r2 - r1);
    int dc = (c2 - c1) / abs(c2 - c1);
    int steps = abs(r2 - r1);
    int captures = 0;
    Piece temp;
    for (int i = 1; i <= steps; i++) {
        temp = board[r1 + dr * i][c1 + dc * i];
        if (temp.isEmpty())
            continue;
        board[r1 + dr * i][c1 + dc * i].color = Color::NONE;
        board[r1 + dr * i][c1 + dc * i].type = Type::NORMAL;
        captures++;
        break;
    }
    board[r2][c2].color = board[r1][c1].color;
    if (r2 == 0 && currentTurn == Color::WHITE) {
        board[r2][c2].type = Type::KING;
    }
    else if (r2 == 7 && currentTurn == Color::BLACK)
        board[r2][c2].type = Type::KING;
    else board[r2][c2].type = board[r1][c1].type;
    board[r1][c1].color = Color::NONE;
    board[r1][c1].type = Type::NORMAL;

    if (continueState.state) {
        continueState.state = false;
        continueState.row = -1;
        continueState.col = -1;
    }

    return captures;
}


//강제로 움직여야하는 말의 목록 얻기

QVector<Position> GameBoard::getPiecesWithForcedCapture() {
//    QMessageBox::information(nullptr, "", currentTurn == Color::BLACK? "black" : "white");
    QVector<Position> piecesWithForcedCapture;

    if (continueState.state)
        piecesWithForcedCapture.push_back(Position(continueState.row, continueState.col));

    else
        for (int i = 0; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                Piece currentPiece = board[i][j];
                if (currentPiece.color == currentTurn) {
                    if (canPieceCapture(i, j))
                        piecesWithForcedCapture.push_back(Position(i, j));
                }
            }
        }
//    QMessageBox::information(nullptr, "", QString("%1").arg(piecesWithForcedCapture.length()));
//    QString messages = "";
//    for (auto position : piecesWithForcedCapture) {
//        messages += QString("row:%1, col:%2\n").arg(position.row).arg(position.col);
//    }
//    QMessageBox::information(nullptr, "", messages);

    return piecesWithForcedCapture;
}

bool GameBoard::canPieceCapture(int r, int c) {
    QVector<int> dr(4), dc(4);
    Piece currentPiece = board[r][c];
    bool result = false;

    dr = {-1, -1, 1, 1};
    dc = {1, -1, 1, -1};

    if (board[r][c].type == Type::NORMAL) {
        for (int i = 0; i < 4; i++) {
            if (!isValidPosition(r + 2 * dr[i], c + 2 * dc[i]))
                continue;
            Piece newPiece = board[r + dr[i]][c + dc[i]];
            if (newPiece.isEmpty() || newPiece.color == currentPiece.color)
                continue;

            if (board[r + 2 * dr[i]][c + 2 * dc[i]].color == Color::NONE) {
                result = true;
                break;
            }
        }
    }

    else {
        for (int i = 0; i < 4; i++) {
            if (result == true)
                break;
            for (int j = 1; j < 8; j++) {
                if (!isValidPosition(r + j * dr[i], c + j * dc[i]))
                    break;
                Piece newPiece = board[r + j * dr[i]][c + j * dc[i]];
                if (newPiece.color == Color::NONE) {
                    continue;
                }
                if (newPiece.color == currentTurn)
                    break;
                if (isValidPosition(r + (j + 1) * dr[i], c + (j + 1) * dc[i])) {
                    if (board[r + (j + 1) * dr[i]][c + (j + 1) * dc[i]].isEmpty()) {
                        result = true;
                        break;
                    }
                }
            }
        }
    }
    return result;
}

void GameBoard::setContinueState(bool state, int r, int c) {
    continueState.state = state;
    continueState.row = r;
    continueState.col = c;
}

QString GameBoard::serialize() const {
    QString result;

    // 1. 보드 상태 저장 (8x8)
    for (int r = 0; r < 8; r++) {
        for (int c = 0; c < 8; c++) {
            Piece p = board[r][c];
            if (p.isEmpty()) {
                result += '.';  // 빈 칸
            } else if (p.color == Color::BLACK) {
                result += (p.type == Type::KING) ? 'K' : 'B';
            } else { // WHITE
                result += (p.type == Type::KING) ? 'Q' : 'W';
            }
        }
        result += '\n';  // 줄바꿈
    }

    // 2. 현재 턴 저장
    result += (currentTurn == Color::WHITE) ? "WHITE\n" : "BLACK\n";

    // 3. ContinueState 저장 (연속 잡기)
    result += QString("%1 %2 %3\n")
        .arg(continueState.state ? 1 : 0)
        .arg(continueState.row)
        .arg(continueState.col);

    return result;
}

void GameBoard::deserialize(const QString& data) {
    QStringList lines = data.split('\n', Qt::SkipEmptyParts);

    // 1. 보드 복원 (처음 8줄)
    for (int r = 0; r < 8; r++) {
        QString line = lines[r];
        for (int c = 0; c < 8; c++) {
            QChar ch = line[c];
            if (ch == '.') {
                board[r][c] = Piece(Color::NONE);
            } else if (ch == 'B') {
                board[r][c] = Piece(Color::BLACK, Type::NORMAL);
            } else if (ch == 'K') {
                board[r][c] = Piece(Color::BLACK, Type::KING);
            } else if (ch == 'W') {
                board[r][c] = Piece(Color::WHITE, Type::NORMAL);
            } else if (ch == 'Q') {
                board[r][c] = Piece(Color::WHITE, Type::KING);
            }
        }
    }

    // 2. 현재 턴 복원 (9번째 줄)
    currentTurn = (lines[8].trimmed() == "WHITE") ? Color::WHITE : Color::BLACK;

    // 3. ContinueState 복원 (10번째 줄)
    QStringList stateParts = lines[9].split(' ');
    if (stateParts.size() == 3) {
        continueState.state = stateParts[0].toInt() == 1;
        continueState.row = stateParts[1].toInt();
        continueState.col = stateParts[2].toInt();
    }
}
