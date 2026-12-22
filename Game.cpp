#include "Game.h"
#include <algorithm>

Game::Game()
{
    restart();
}

void Game::restart()
{
    board = {};
    lines = 0;
    spawn();
}

void Game::spawn()
{
    current = Piece::random(Columns / 2 - 1);
    over = !fits(current);
}

bool Game::fits(const Piece& piece, int dx, int dy) const
{
    for (Block block : piece.blocks) {
        int x = piece.x + block.x + dx;
        int y = piece.y + block.y + dy;
        if (x < 0 || x >= Columns || y < 0 || y >= Rows) return false;
        if (board[y][x] != 0) return false;
    }
    return true;
}

void Game::move(int direction)
{
    if (over || (direction != -1 && direction != 1)) return;
    if (fits(current, direction, 0)) current.x += direction;
}

void Game::rotate()
{
    if (over) return;
    Piece candidate = current;
    candidate.rotate();
    for (Block block : candidate.blocks) {
        candidate.x = std::clamp(candidate.x, -block.x, Columns - 1 - block.x);
        candidate.y = std::clamp(candidate.y, -block.y, Rows - 1 - block.y);
    }
    if (fits(candidate)) current = candidate;
}

void Game::stepDown()
{
    if (over) return;
    if (fits(current, 0, 1)) {
        ++current.y;
    } else {
        lockPiece();
    }
}

void Game::hardDrop()
{
    if (over) return;
    while (fits(current, 0, 1)) {
        ++current.y;
    }
    lockPiece();
}

void Game::lockPiece()
{
    for (Block block : current.blocks) {
        board[current.y + block.y][current.x + block.x] = current.shape;
    }
    clearLines();
    spawn();
}

void Game::clearLines()
{
    int previousLines = lines;
    for (int y = 0; y < Rows; ++y) {
        const Row& row = board[y];
        if (std::find(row.begin(), row.end(), 0) == row.end()) {
            eraseRow(y);
            ++lines;
        }
    }

    int bonusRows = lines / 3 - previousLines / 3;
    for (int i = 0; i < bonusRows; ++i) eraseRow(Rows - 1);
}

void Game::eraseRow(int y)
{
    for (int row = y; row > 0; --row) {
        board[row] = board[row - 1];
    }
    board[0].fill(0);
}
