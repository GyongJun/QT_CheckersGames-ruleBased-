#ifndef COMMON_H
#define COMMON_H

#endif // COMMON_H

struct Position {
    int row = -1;
    int col = -1;
    Position() = default;
    Position(int r, int c): row(r), col(c) {};
};

struct ContinueState {
    bool state = false;
    int row = -1;
    int col = -1;

    ContinueState() = default;
    ContinueState(bool st, int r, int c) : state(st), row(r), col(c) {};
};
