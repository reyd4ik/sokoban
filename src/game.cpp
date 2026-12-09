#include "game.hpp"

Game::Game(Level lvl)
    : level_(std::move(lvl)),
      playerX_(level_.playerX),
      playerY_(level_.playerY),
      boxes_(level_.boxes) {}

bool Game::isWall(int x, int y) const {
    if (x < 0 || y < 0 || y >= level_.height || x >= level_.width) {
        return true;
    }
    return level_.tiles[y][x] == '#';
}

int Game::boxIndexAt(int x, int y) const {
    for (int i = 0; i < static_cast<int>(boxes_.size()); ++i) {
        if (boxes_[i].first == x && boxes_[i].second == y) {
            return i;
        }
    }
    return -1;
}

bool Game::isBoxOnGoal(int boxIndex) const {
    if (boxIndex < 0 || boxIndex >= static_cast<int>(boxes_.size())) {
        return false;
    }
    int bx = boxes_[boxIndex].first;
    int by = boxes_[boxIndex].second;
    if (bx < 0 || by < 0 || by >= level_.height || bx >= level_.width) {
        return false;
    }
    return level_.tiles[by][bx] == '.';
}

void Game::tryMove(int dx, int dy) {
    int nx = playerX_ + dx;
    int ny = playerY_ + dy;

    if (isWall(nx, ny)) {
        return;
    }

    int bi = boxIndexAt(nx, ny);
    if (bi >= 0) {
        int bx2 = nx + dx;
        int by2 = ny + dy;
        if (isWall(bx2, by2) || boxIndexAt(bx2, by2) >= 0) {
            return;
        }
        boxes_[bi] = {bx2, by2};
    }

    playerX_ = nx;
    playerY_ = ny;
    moves_++;
}

void Game::reset() {
    playerX_ = level_.playerX;
    playerY_ = level_.playerY;
    boxes_ = level_.boxes;
    moves_ = 0;
}

bool Game::isSolved() const {
    for (int i = 0; i < static_cast<int>(boxes_.size()); ++i) {
        if (!isBoxOnGoal(i)) {
            return false;
        }
    }
    return true;
}