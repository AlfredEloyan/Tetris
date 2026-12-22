#pragma once

#include "Piece.h"
#include <array>

class Game {
public:
    static constexpr int Columns = 12;
    static constexpr int Rows = 18;

    Game();
    void restart();
    void move(int direction);
    void rotate();
    void stepDown();
    void hardDrop();

    int cell(int x, int y) const { return board[y][x]; }
    const Piece& activePiece() const { return current; }
    int score() const { return lines * 100; }
    bool isOver() const { return over; }

private:
    using Row = std::array<int, Columns>;
    std::array<Row, Rows> board{};
    Piece current;
    int lines = 0;
    bool over = false;

    void spawn();
    bool fits(const Piece& piece, int dx = 0, int dy = 0) const;
    void lockPiece();
    void clearLines();
    void eraseRow(int y);
};
