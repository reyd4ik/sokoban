#pragma once
#include <string>
#include <vector>
#include <optional>
#include <utility>

struct Level {
    std::vector<std::string> tiles;
    std::vector<std::pair<int,int>> boxes;
    std::vector<std::vector<bool>> isFloor;
    int playerX = -1, playerY = -1;
    int width = 0, height = 0;              
    std::string name;
};

class LevelParser {
public:
    static std::optional<Level> fromFile(const std::string& path); 
    static std::optional<Level> fromText(const std::string& text, const std::string& name = "");
};