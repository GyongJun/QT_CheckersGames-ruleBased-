#ifndef PIECE_H
#define PIECE_H

enum class Type {NORMAL, KING};
enum class Color {NONE, BLACK, WHITE};

class Piece
{
private:


public:
    Color color = Color::NONE;
    Type type = Type::NORMAL;

    Piece() = default;
    Piece(Color c, Type t = Type::NORMAL) : color(c), type(t) {};

    bool isEmpty() const {return color == Color::NONE;}
};

#endif // PIECE_H
