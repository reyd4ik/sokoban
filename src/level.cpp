#include "level.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <queue>

std::optional<Level> LevelParser::fromText(const std::string& text, const std::string& name) {
    Level lvl;
    lvl.name = name;

    std::istringstream in(text);
    std::string line;
    int y = 0;
    
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r'){
            line.pop_back();
        } 
        if (line.empty()){
            continue;
        } 

        std::string staticRow;
        staticRow.reserve(line.size());

        for (int x = 0; x < (int)line.size(); x++) {
            char c = line[x];
            switch (c) {
                case '#': staticRow += '#'; break;
                case ' ': staticRow += ' '; break;
                case '.': staticRow += '.'; break;
                case '@': lvl.playerX = x; lvl.playerY = y; staticRow += ' '; break;
                case '+': lvl.playerX = x; lvl.playerY = y; staticRow += '.'; break;
                case '$': lvl.boxes.push_back({x, y}); staticRow += ' '; break;
                case '*': lvl.boxes.push_back({x, y}); staticRow += '.'; break;
                default:
                    std::cerr << "Неизвестный символ: '" << c << "'\n";
                    return std::nullopt;
            }
        }
        lvl.tiles.push_back(std::move(staticRow));
        y++;
    }

    if (lvl.tiles.empty()){
        return std::nullopt;
    } 
    lvl.height = (int)lvl.tiles.size();
    lvl.width  = 0;
    for (auto& r : lvl.tiles){
        lvl.width = std::max(lvl.width, (int)r.size());
    } 

    for (auto& r : lvl.tiles){
        r.resize(lvl.width, ' ');
    } 

    if (lvl.playerX < 0) {
        std::cerr << "Нет игрока (@)\n"; return std::nullopt;
    }

    lvl.isFloor.assign(lvl.height, std::vector<bool>(lvl.width, false));
    std::queue<std::pair<int, int>> q;
    
    if (lvl.playerX >= 0 && lvl.playerY >= 0) {
        q.push({lvl.playerX, lvl.playerY});
        lvl.isFloor[lvl.playerY][lvl.playerX] = true;

        int dx[] = {0, 0, 1, -1};
        int dy[] = {1, -1, 0, 0};

        while (!q.empty()) {
            auto [cx, cy] = q.front();
            q.pop();

            for (int i = 0; i < 4; ++i) {
                int nx = cx + dx[i];
                int ny = cy + dy[i];
                if (nx >= 0 && nx < lvl.width && ny >= 0 && ny < lvl.height) {
                    if (!lvl.isFloor[ny][nx] && lvl.tiles[ny][nx] != '#') {
                        lvl.isFloor[ny][nx] = true;
                        q.push({nx, ny});
                    }
                }
            }
        }
    }
    int goals = 0;
    for (auto& r : lvl.tiles){
        for (char c : r){
            if (c == '.'){
                goals++;    
            }
        }
    }  
    if (goals != (int)lvl.boxes.size()) {
        std::cerr << "Ящиков (" << lvl.boxes.size()<< ") не совпадает с целями (" << goals << ")\n";
        return std::nullopt;
    }
    return lvl;
}

std::optional<Level> LevelParser::fromFile(const std::string& path) {
    std::ifstream f(path);
    if (!f) {
        std::cerr << "Не открыть " << path << "\n"; 
        return std::nullopt; 
    }
    std::string text;
    std::string line;
    while (std::getline(f, line)) {
        text += line + "\n";
    }
    return fromText(text, path);
}