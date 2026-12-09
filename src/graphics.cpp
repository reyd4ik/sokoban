#include "graphics.hpp"
#include <filesystem>
#include <algorithm>
#include <cmath>

static std::vector<Skin> skins = {
    { BLUE, DARKGRAY, BROWN, ORANGE, "Classic" },
    { RED, MAROON, GOLD, YELLOW, "Fire" },
    { GREEN, DARKGREEN, LIME, WHITE, "Nature" },
};
static int currentSkinIndex = 0;

int GetSkinsCount() { 
    return static_cast<int>(skins.size()); 
}

int GetCurrentSkinIndex() { 
    return currentSkinIndex; 
}

const Skin& GetCurrentSkin() { 
    return skins[currentSkinIndex]; 
}
void NextSkin() { 
    currentSkinIndex = (currentSkinIndex + 1) % GetSkinsCount(); 
}

void PrevSkin() { 
    currentSkinIndex = (currentSkinIndex - 1 + GetSkinsCount()) % GetSkinsCount(); 
}

static std::string FormatLevelTitle(const std::string& path) {
    std::string stem = std::filesystem::path(path).stem().string();
    const std::string prefix = "level_";
    if (stem.rfind(prefix, 0) == 0 && stem.size() > prefix.size()) {
        return "LEVEL " + stem.substr(prefix.size());
    }
    return "LEVEL " + stem;
}

static void DrawButton(Rectangle rect, const char* text, bool selected) {
    DrawRectangleRec(rect, selected ? LIGHTGRAY : GRAY);
    int textWidth = MeasureText(text, 30);
    DrawText(text, static_cast<int>(rect.x + (rect.width - textWidth) / 2), static_cast<int>(rect.y + (rect.height - 30) / 2), 30, selected ? BLACK : DARKGRAY);
}

void DrawMenu(int menuSelection) {
    int screenW = GetScreenWidth();
    int screenH = GetScreenHeight();

    const char* title = "SOKOBAN";
    int titleSize = 60;
    int titleW = MeasureText(title, titleSize);

    float btnW = 300.0f;
    float btnH = 50.0f;
    float btnGap = 20.0f;
    const char* labels[5] = { "PLAY", "LEVELS", "SKINS", "SETTINGS", "EXIT" };

    float blockHeight = titleSize + 50.0f + 5 * btnH + 4 * btnGap;
    float startY = std::max(30.0f, (screenH - blockHeight) / 2.0f);
    float btnX = (screenW - btnW) / 2.0f;

    DrawText(title, static_cast<int>((screenW - titleW) / 2.0f), static_cast<int>(startY), titleSize,DARKGRAY);

    float firstBtnY = startY + titleSize + 50.0f;
    for (int i = 0; i < 5; ++i) {
        Rectangle rect = { btnX, firstBtnY + i * (btnH + btnGap), btnW, btnH };
        DrawButton(rect, labels[i], menuSelection == i);
    }
}

void DrawLevels(const std::vector<std::string>& levelPaths, const std::map<std::string, int>& bestScores, int levelSelection, const std::string& errorMessage) {
    int screenW = GetScreenWidth();
    int screenH = GetScreenHeight();

    DrawText("SELECT LEVEL", screenW / 2 - MeasureText("SELECT LEVEL", 40) / 2, 40, 40, DARKGRAY);

    if (levelPaths.empty()) {
        DrawText("No level_*.txt files found", 200, 180, 30, RED);
        DrawText("Press ESC to go back", 20, screenH - 40, 20, GRAY);
        return;
    }

    int count = static_cast<int>(levelPaths.size());
    int visibleCount = std::min(10, count);

    int clampedSelection = std::clamp(levelSelection, 0, count - 1);
    static int windowStart = 0;
    if (count <= visibleCount) {
        windowStart = 0;
    } else {
        if (clampedSelection < windowStart) {
            windowStart = clampedSelection;
        } else if (clampedSelection >= windowStart + visibleCount) {
            windowStart = clampedSelection - visibleCount + 1;
        }
        windowStart = std::clamp(windowStart, 0, count - visibleCount);
    }

    int topY = 110;
    int rowStep = 36;
    int startX = std::max(80, screenW / 2 - 190);

    if (windowStart > 0) {
        DrawText("... more above ...", startX, topY - 26, 20, GRAY);
    }

    for (int row = 0; row < visibleCount; ++row) {
        int idx = windowStart + row;
        int y = topY + row * rowStep;

        std::string name = FormatLevelTitle(levelPaths[idx]);
        std::string scoreText;
        auto it = bestScores.find(levelPaths[idx]);
        if (it != bestScores.end()) {
            scoreText = " | Best: " + std::to_string(it->second);
        }
        std::string displayText = name + scoreText;

        DrawText(displayText.c_str(), startX, y, 28, (idx == clampedSelection) ? BLUE : DARKGRAY);
    }

    if (windowStart + visibleCount < count) {
        DrawText("... more below ...", startX, topY + visibleCount * rowStep + 4, 20, GRAY);
    }

    if (!errorMessage.empty()) {
        DrawText(errorMessage.c_str(), 40, screenH - 75, 20, RED);
    }

    DrawText("Press ESC to go back", 20, screenH - 40, 20, GRAY);
}

void DrawSkins() {
    int screenW = GetScreenWidth();
    int screenH = GetScreenHeight();

    const char* title = "SELECT SKIN";
    int titleSize = 40;
    int itemSize = 30;
    int itemStep = 50;
    int count = GetSkinsCount();

    int previewW = 140;
    int previewH = 40;
    int blockH = titleSize + 40 + count * itemStep + 35 + previewH;
    int startY = std::max(30, (screenH - blockH) / 2);

    DrawText(title, screenW / 2 - MeasureText(title, titleSize) / 2, startY, titleSize, DARKGRAY);

    int listY = startY + titleSize + 40;
    for (int i = 0; i < count; ++i) {
        const char* skinName = skins[i].name.c_str();
        int textW = MeasureText(skinName, itemSize);
        DrawText(skinName,
                 screenW / 2 - textW / 2,
                 listY + i * itemStep,
                 itemSize,
                 (i == currentSkinIndex) ? BLUE : DARKGRAY);
    }

    int previewLabelY = listY + count * itemStep + 20;
    int previewX = screenW / 2 - previewW / 2;
    int previewY = previewLabelY + 26;

    DrawText("Preview:", previewX, previewLabelY, 20, DARKGRAY);
    DrawRectangle(previewX, previewY, 40, 40, skins[currentSkinIndex].playerColor);
    DrawRectangle(previewX + 50, previewY, 40, 40, skins[currentSkinIndex].wallColor);
    DrawRectangle(previewX + 100, previewY, 40, 40, skins[currentSkinIndex].boxColor);

    DrawText("Press ESC to go back", 20, screenH - 40, 20, GRAY);
}

void DrawSettings(int settingsSelection, float sfxVolume, float musicVolume, bool fullscreen) {
    int screenW = GetScreenWidth();
    int screenH = GetScreenHeight();

    const char* title = "SETTINGS";
    int titleSize = 40;
    int lineSize = 30;
    int lineStep = 60;

    int sfxPercent = static_cast<int>(std::lround(sfxVolume * 100.0f));
    int musicPercent = static_cast<int>(std::lround(musicVolume * 100.0f));

    std::string lines[4] = {
        "SFX Volume: < " + std::to_string(sfxPercent) + "% >",
        "Music Volume: < " + std::to_string(musicPercent) + "% >",
        std::string("Fullscreen: ") + (fullscreen ? "ON" : "OFF"),
        "Controls"
    };

    int blockH = titleSize + 55 + 4 * lineStep;
    int startY = std::max(30, (screenH - blockH) / 2);

    DrawText(title, screenW / 2 - MeasureText(title, titleSize) / 2, startY, titleSize, DARKGRAY);

    int listY = startY + titleSize + 55;
    for (int i = 0; i < 4; ++i) {
        int textW = MeasureText(lines[i].c_str(), lineSize);
        DrawText(lines[i].c_str(), screenW / 2 - textW / 2, listY + i * lineStep, lineSize, settingsSelection == i ? BLUE : DARKGRAY);
    }
    DrawText("UP/DOWN - Select | LEFT/RIGHT - Volume | ENTER - Open | ESC - Back", 20, screenH - 40, 20, GRAY);
}

void DrawControls() {
    int screenW = GetScreenWidth();
    int screenH = GetScreenHeight();

    const char* title = "CONTROLS";
    const char* hint = "WASD / Arrow keys - Move";
    int titleSize = 40;
    int hintSize = 30;

    int blockH = titleSize + 80 + hintSize;
    int startY = std::max(30, (screenH - blockH) / 2);

    DrawText(title, screenW / 2 - MeasureText(title, titleSize) / 2, startY, titleSize, DARKGRAY);
    DrawText(hint, screenW / 2 - MeasureText(hint, hintSize) / 2, startY + titleSize + 80, hintSize, DARKGRAY);
    DrawText("Press ESC to go back", 20, screenH - 40, 20, GRAY);
}

void DrawGame(const Game& game, const std::string& currentLevelPath, const std::map<std::string, int>& bestScores, bool hasNextLevel) {
    const Level& level = game.level();
    if (level.width <= 0 || level.height <= 0) {
        return;
    }

    const Skin& skin = GetCurrentSkin();

    float targetWidth = GetScreenWidth() * (2.0f / 3.0f);
    float targetHeight = GetScreenHeight() * (2.0f / 3.0f);

    float tileW = targetWidth / static_cast<float>(level.width);
    float tileH = targetHeight / static_cast<float>(level.height);
    float tileSize = std::min(tileW, tileH);

    float offsetX = (GetScreenWidth() - (level.width * tileSize)) / 2.0f;
    float offsetY = (GetScreenHeight() - (level.height * tileSize)) / 2.0f;

    for (int y = 0; y < level.height; y++) {
        for (int x = 0; x < level.width; x++) {
            Rectangle rect = { offsetX + x * tileSize, offsetY + y * tileSize, tileSize, tileSize };
            char tile = level.tiles[y][x];

            if (tile == '#') {
                DrawRectangleRec(rect, skin.wallColor);
                DrawRectangleLinesEx(rect, 2, BLACK);
            } else {
                if (y < static_cast<int>(level.isFloor.size()) &&
                    x < static_cast<int>(level.isFloor[y].size()) &&
                    level.isFloor[y][x]) {
                    DrawRectangleRec(rect, LIGHTGRAY);
                }

                if (tile == '.') {
                    DrawCircle(static_cast<int>(offsetX + x * tileSize + tileSize / 2),
                               static_cast<int>(offsetY + y * tileSize + tileSize / 2),
                               tileSize / 6.0f,
                               skin.goalColor);
                }
            }
        }
    }

    const auto& boxes = game.boxes();
    for (int i = 0; i < static_cast<int>(boxes.size()); ++i) {
        int bx = boxes[i].first;
        int by = boxes[i].second;
        float padding = tileSize * 0.1f;
        Rectangle rect = {
            offsetX + bx * tileSize + padding,
            offsetY + by * tileSize + padding,
            tileSize - padding * 2,
            tileSize - padding * 2
        };
        DrawRectangleRec(rect, game.isBoxOnGoal(i) ? GREEN : skin.boxColor);
        DrawRectangleLinesEx(rect, 2, BLACK);
    }

    float px = offsetX + game.playerX() * tileSize + tileSize / 2.0f;
    float py = offsetY + game.playerY() * tileSize + tileSize / 2.0f;
    DrawCircle(static_cast<int>(px), static_cast<int>(py), tileSize / 3.0f, skin.playerColor);

    DrawText(TextFormat("Moves: %d", game.moves()), 20, 20, 30, DARKGRAY);
    auto it = bestScores.find(currentLevelPath);
    int best = (it != bestScores.end()) ? it->second : 0;
    DrawText(TextFormat("Best: %d", best), 20, 60, 20, GRAY);

    DrawText("ESC - Menu | R - Reset", 20, GetScreenHeight() - 40, 20, GRAY);

    if (game.isSolved()) {
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(RAYWHITE, 0.85f));
        DrawText("LEVEL SOLVED!", GetScreenWidth() / 2 - MeasureText("LEVEL SOLVED!", 50) / 2, GetScreenHeight() / 2 - 70, 50, GREEN);
        DrawText(TextFormat("Moves: %d", game.moves()), GetScreenWidth() / 2 - MeasureText(TextFormat("Moves: %d", game.moves()), 30) / 2, GetScreenHeight() / 2, 30, DARKGRAY);

        if (hasNextLevel) {
            const char* nextHint = "Press ENTER or N for next level";
            DrawText(nextHint, GetScreenWidth() / 2 - MeasureText(nextHint, 24) / 2, GetScreenHeight() / 2 + 50, 24, BLUE);
        } else {
            const char* doneHint = "All levels completed!";
            DrawText(doneHint, GetScreenWidth() / 2 - MeasureText(doneHint, 24) / 2, GetScreenHeight() / 2 + 50, 24, DARKGREEN);
        }

        const char* menuHint = "Press SPACE for levels menu";
        DrawText(menuHint, GetScreenWidth() / 2 - MeasureText(menuHint, 20) / 2, GetScreenHeight() / 2 + 90, 20, GRAY);
    }
}