#include "Piece.h"
#include <iterator>
#include <random>

Piece Piece::random(int startColumn)
{
    static const Piece pieces[] = {
        {0, 1, I, {{{-1, 0}, {0, 0}, {1, 0}, {2, 0}}}},
        {0, 1, O, {{{0, -1}, {1, -1}, {0, 0}, {1, 0}}}},
        {0, 1, T, {{{-1, 0}, {0, 0}, {1, 0}, {0, -1}}}},
        {0, 1, J, {{{-1, -1}, {-1, 0}, {0, 0}, {1, 0}}}},
        {0, 1, L, {{{1, -1}, {-1, 0}, {0, 0}, {1, 0}}}},
        {0, 1, S, {{{0, -1}, {1, -1}, {-1, 0}, {0, 0}}}},
        {0, 1, Z, {{{-1, -1}, {0, -1}, {0, 0}, {1, 0}}}}
    };

    static std::mt19937 generator(std::random_device{}());
    std::uniform_int_distribution<int> pick(0, std::size(pieces) - 1);
    Piece piece = pieces[pick(generator)];
    piece.x = startColumn;
    return piece;
}

void Piece::rotate()
{
    if (shape == O) return;

    for (Block& block : blocks) {
        if (shape == I) {
            block = {1 - block.y, block.x};
        } else {
            block = {-block.y, block.x};
        }
    }
}
