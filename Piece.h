#pragma once

#include <array>

struct Block {
    int x;
    int y;
};

struct Piece {
    enum Shape { I = 1, O, T, J, L, S, Z };

    int x = 0;
    int y = 0;
    Shape shape = I;
    std::array<Block, 4> blocks{};

    static Piece random(int startColumn);
    void rotate();
};
