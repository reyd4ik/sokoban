#include "game.hpp"

Game::Game(Level lvl): level_(std::move(lvl)),playerX_(level_.playerX),playerY_(level_.playerY),boxes_(level_.boxes) {}


bool Game::isWall(int x, int y) const {
    if (x < 0 || y < 0 || y >= level_.height || x >= level_.width){
        return true;
    }
    return level_.tiles[y][x] == '#';
}

int Game::boxIndexAt(int x, int y) const {
    for (int i = 0; i < (int)boxes_.size(); ++i){
        if (boxes_[i].first == x && boxes_[i].second == y){
            return i;
        }
    }   
    return -1; 
}


void Game::tryMove(int dx, int dy) {
    int nx = playerX_ + dx;
    int ny = playerY_ + dy;

    if (isWall(nx, ny)){
        return;
    } 

    int bi = boxIndexAt(nx, ny);
    if (bi >= 0) {
        int bx2 = nx + dx, by2 = ny + dy;
        if (isWall(bx2, by2)){
            return;
        }
        if (boxIndexAt(bx2, by2) >= 0){
            return;
        }
        boxes_[bi] = {bx2, by2};
    }
    playerX_ = nx;
    playerY_ = ny;
}

void Game::reset() {
    playerX_ = level_.playerX;
    playerY_ = level_.playerY;
    boxes_   = level_.boxes;
}

bool Game::isSolved() const {
    for (auto [x, y] : boxes_){
        if (level_.tiles[y][x] != '.'){
            return false;
        } 
    }
    return true;
}