#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "gameboard.h"
#include "piece.h"

// ============================================================
// Test 1: Initial Board Setup
// ============================================================
TEST_CASE("Initial board setup") {
    GameBoard board;
    board.initBoard();

    CHECK(board.getPiece(0, 0).color == Color::BLACK);
    CHECK(board.getPiece(0, 1).isEmpty());
    CHECK(board.getPiece(1, 0).isEmpty());
    CHECK(board.getPiece(1, 1).color == Color::BLACK);
    CHECK(board.getPiece(2, 0).color == Color::BLACK);
    CHECK(board.getPiece(2, 1).isEmpty());

    CHECK(board.getPiece(3, 0).isEmpty());
    CHECK(board.getPiece(3, 1).isEmpty());
    CHECK(board.getPiece(4, 0).isEmpty());
    CHECK(board.getPiece(4, 1).isEmpty());

    CHECK(board.getPiece(5, 0).isEmpty());
    CHECK(board.getPiece(5, 1).color == Color::WHITE);
    CHECK(board.getPiece(6, 0).color == Color::WHITE);
    CHECK(board.getPiece(6, 1).isEmpty());
    CHECK(board.getPiece(7, 0).isEmpty());
    CHECK(board.getPiece(7, 1).color == Color::WHITE);
}

// ============================================================
// Test 2: Basic Move - Forward Diagonal
// ============================================================
TEST_CASE("Basic move - normal piece moves forward diagonally") {
    GameBoard board;
    board.initBoard();

    board.changeCurrentTurn();

    CHECK(board.isPossibleMove(2, 0, 3, 1) == true);
    CHECK(board.isPossibleMove(2, 2, 3, 1) == true);
    CHECK(board.isPossibleMove(2, 2, 3, 3) == true);
}

// ============================================================
// Test 3: Capture - Jump Over Opponent (수정됨!)
// ============================================================
TEST_CASE("Capture - jump over opponent piece") {
    GameBoard board;
    board.initBoard();

    board.changeCurrentTurn();

    // (2,0) → (3,1) → (4,2) 올바른 대각선 경로!
    board.setPiece(2, 0, Piece(Color::BLACK, Type::NORMAL));
    board.setPiece(3, 1, Piece(Color::WHITE, Type::NORMAL));
    board.setPiece(4, 2, Piece(Color::NONE));  // ⭐ 수정!

    CHECK(board.isPossibleMove(2, 0, 4, 2) == true);  // ⭐ 수정!
}

// ============================================================
// Test 4: Forced Capture (수정됨!)
// ============================================================
TEST_CASE("Forced capture - must capture when possible") {
    GameBoard board;
    board.initBoard();

    board.changeCurrentTurn();

    board.setPiece(2, 0, Piece(Color::BLACK, Type::NORMAL));
    board.setPiece(3, 1, Piece(Color::WHITE, Type::NORMAL));
    board.setPiece(4, 2, Piece(Color::NONE));  // ⭐ 수정!

    QVector<Position> forced = board.getPiecesWithForcedCapture();

    REQUIRE(forced.length() > 0);
    CHECK(forced[0].row == 2);
    CHECK(forced[0].col == 0);
}

// ============================================================
// Test 5: King Promotion
// ============================================================
TEST_CASE("King promotion - piece becomes king at opponent's end") {
    GameBoard board;
    board.initBoard();

    board.changeCurrentTurn();

    board.setPiece(6, 0, Piece(Color::BLACK, Type::NORMAL));
    board.setPiece(7, 1, Piece(Color::NONE));
    board.executeMove(6, 0, 7, 1);

    CHECK(board.getPiece(7, 1).type == Type::KING);
    CHECK(board.getPiece(7, 1).color == Color::BLACK);

    board.changeCurrentTurn();
    board.setPiece(1, 0, Piece(Color::WHITE, Type::NORMAL));
    board.setPiece(0, 1, Piece(Color::NONE));
    board.executeMove(1, 0, 0, 1);

    CHECK(board.getPiece(0, 1).type == Type::KING);
    CHECK(board.getPiece(0, 1).color == Color::WHITE);
}

// ============================================================
// Test 6: King Movement
// ============================================================
TEST_CASE("King movement - king moves multiple squares diagonally") {
    GameBoard board;
    board.initBoard();

    board.changeCurrentTurn();

    board.setPiece(2, 0, Piece(Color::BLACK, Type::KING));

    // (3,3) → (4,4) → (5,5) 올바른 대각선 경로
    CHECK(board.isPossibleMove(2, 0, 4, 2) == true);
    CHECK(board.isPossibleMove(2, 0, 2, 5) == false);
}

// ============================================================
// Test 7: Turn Alternation
// ============================================================
TEST_CASE("Turn alternation - turns switch correctly") {
    GameBoard board;
    board.initBoard();

    CHECK(board.getCurrentTurn() == Color::WHITE);
    board.changeCurrentTurn();
    CHECK(board.getCurrentTurn() == Color::BLACK);
    board.changeCurrentTurn();
    CHECK(board.getCurrentTurn() == Color::WHITE);
}
