#pragma once
#include <vector>
#include <utility>
#include "level.hpp" 

class Game {
public:
    explicit Game(Level lvl);

    void tryMove(int dx, int dy);
    void reset();

    bool isSolved() const; 
    int  playerX() const { 
        return playerX_; 
    }
    int  playerY() const { 
        return playerY_; 
    }
    const std::vector<std::pair<int,int>>& boxes() const {
        return boxes_;
    }
    const Level& level() const { 
        return level_; 
    }

private:
    Level level_;
    int   playerX_ = 0, playerY_ = 0;
    std::vector<std::pair<int,int>> boxes_;

    bool isWall(int x, int y) const;
    int  boxIndexAt(int x, int y) const;
};