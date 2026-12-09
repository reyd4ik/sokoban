#include <raylib.h>
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include <map>
#include <memory>
#include <algorithm>
#include <filesystem>
#include <cctype>
#include "level.hpp"
#include "game.hpp"
#include "graphics.hpp"
#include "audio.hpp"

namespace fs = std::filesystem;

std::vector<std::string> levelPaths;
std::map<std::string, int> bestScores;

std::string ExtractLevelName(const std::string& path) {
    std::string stem = fs::path(path).stem().string();
    const std::string prefix = "level_";
    if (stem.rfind(prefix, 0) == 0 && stem.size() > prefix.size()) {
        return stem.substr(prefix.size());
    }
    return "";
}

bool IsUnsignedInt(const std::string& s) {
    if (s.empty()) {
        return false;
    }
    for (char c : s) {
        if (!std::isdigit(static_cast<unsigned char>(c))) {
            return false;
        }
    }
    return true;
}

bool CompareLevelPaths(const std::string& a, const std::string& b) {
    std::string na = ExtractLevelName(a);
    std::string nb = ExtractLevelName(b);
    bool numA = IsUnsignedInt(na);
    bool numB = IsUnsignedInt(nb);

    if (numA && numB) {
        int va = std::stoi(na);
        int vb = std::stoi(nb);
        if (va != vb) {
            return va < vb;
        }
    } else if (numA != numB) {
        return numA;
    }
    return na < nb;
}

void LoadLevels() {
    levelPaths.clear();
#ifdef LEVELS_DIR
    std::string dir = LEVELS_DIR;
#else
    std::string dir = "levels";
#endif
    if (fs::exists(dir) && fs::is_directory(dir)) {
        for (const auto& entry : fs::directory_iterator(dir)) {
            if (entry.is_regular_file() && entry.path().extension() == ".txt") {
                std::string lvlName = ExtractLevelName(entry.path().string());
                if (!lvlName.empty()) {
                    levelPaths.push_back(entry.path().string());
                }
            }
        }
    }

    std::sort(levelPaths.begin(), levelPaths.end(), CompareLevelPaths);
}

void LoadScores() {
    bestScores.clear();
    std::ifstream f("scores.txt");
    if (!f) {
        return;
    }
    std::string path;
    int moves = 0;
    while (f >> std::quoted(path) >> moves) {
        bestScores[path] = moves;
    }
}

void SaveScore(const std::string& path, int moves) {
    bestScores[path] = moves;
    std::ofstream f("scores.txt");
    if (!f) {
        return;
    }
    for (const auto& [p, m] : bestScores) {
        f << std::quoted(p) << " " << m << "\n";
    }
}

bool StartLevelByIndex(int index,
                       int& currentLevelIndex,
                       std::unique_ptr<Game>& game,
                       std::string& currentLevelPath,
                       Screen& currentScreen,
                       std::string& errorMessage) {
    if (index < 0 || index >= static_cast<int>(levelPaths.size())) {
        errorMessage = "Invalid level index.";
        return false;
    }
    const std::string& path = levelPaths[index];
    auto lvl = LevelParser::fromFile(path);
    if (!lvl) {
        std::string fileName = fs::path(path).filename().string();
        errorMessage = "Failed to load " + fileName + ": check boxes, goals, player (@) and symbols.";
        return false;
    }
    errorMessage.clear();
    StopWinSfx();
    currentLevelIndex = index;
    currentLevelPath = path;
    game = std::make_unique<Game>(std::move(*lvl));
    currentScreen = Screen::GAME;
    return true;
}

void SetFullscreenMode(bool enable) {
    bool currentlyFullscreen = IsWindowFullscreen();
    if (enable && !currentlyFullscreen) {
        int monitor = GetCurrentMonitor();
        int mw = GetMonitorWidth(monitor);
        int mh = GetMonitorHeight(monitor);
        SetWindowSize(mw, mh);
        ToggleFullscreen();
    } else if (!enable && currentlyFullscreen) {
        ToggleFullscreen();
        SetWindowSize(800, 600);
    }
}

void HandlePlayerMove(Game& game, int dx, int dy) {
    if (game.isSolved()) {
        return;
    }

    int oldX = game.playerX();
    int oldY = game.playerY();
    std::vector<std::pair<int, int>> oldBoxes = game.boxes();

    game.tryMove(dx, dy);

    if (game.playerX() == oldX && game.playerY() == oldY) {
        return;
    }

    bool pushedBox = false;
    int movedBoxIndex = -1;
    const auto& newBoxes = game.boxes();
    for (int i = 0; i < static_cast<int>(newBoxes.size()); ++i) {
        if (newBoxes[i] != oldBoxes[i]) {
            pushedBox = true;
            movedBoxIndex = i;
            break;
        }
    }

    if (game.isSolved()) {
        PlaySfx(SoundEffect::WIN);
    } else if (pushedBox) {
        if (movedBoxIndex >= 0 && game.isBoxOnGoal(movedBoxIndex)) {
            PlaySfx(SoundEffect::GOAL);
        } else {
            PlaySfx(SoundEffect::PUSH);
        }
    } else {
        PlaySfx(SoundEffect::STEP);
    }
}

int main() {
    LoadLevels();
    LoadScores();

    InitWindow(800, 600, "Sokoban C++");
    SetWindowState(FLAG_WINDOW_RESIZABLE);
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);
    InitAudioSystem();

    Screen currentScreen = Screen::MENU;
    int menuSelection = 0;
    int levelSelection = 0;
    int currentLevelIndex = -1;
    int settingsSelection = 0;
    bool fullscreen = false;
    std::string levelErrorMessage;

    std::unique_ptr<Game> game;
    std::string currentLevelPath;

    while (!WindowShouldClose()) {
        bool inGame = (currentScreen == Screen::GAME && game != nullptr);
        SetMusicPlaying(inGame);
        UpdateMusicPlayback();

        if (currentScreen == Screen::MENU) {
            if (IsKeyPressed(KEY_DOWN)) menuSelection = (menuSelection + 1) % 5;
            if (IsKeyPressed(KEY_UP)) menuSelection = (menuSelection + 4) % 5;

            if (IsKeyPressed(KEY_ENTER)) {
                if (menuSelection == 0) {
                    if (!levelPaths.empty()) {
                        levelSelection = 0;
                        if (!StartLevelByIndex(0, currentLevelIndex, game, currentLevelPath, currentScreen, levelErrorMessage)) {
                            currentScreen = Screen::LEVELS;
                        }
                    }
                } else if (menuSelection == 1) {
                    levelErrorMessage.clear();
                    currentScreen = Screen::LEVELS;
                } else if (menuSelection == 2) {
                    currentScreen = Screen::SKINS;
                } else if (menuSelection == 3) {
                    settingsSelection = 0;
                    currentScreen = Screen::SETTINGS;
                } else if (menuSelection == 4) {
                    break;
                }
            }
        } else if (currentScreen == Screen::LEVELS) {
            if (IsKeyPressed(KEY_ESCAPE)) {
                levelErrorMessage.clear();
                currentScreen = Screen::MENU;
            } else if (!levelPaths.empty()) {
                int count = static_cast<int>(levelPaths.size());
                if (IsKeyPressed(KEY_DOWN)) levelSelection = (levelSelection + 1) % count;
                if (IsKeyPressed(KEY_UP)) levelSelection = (levelSelection - 1 + count) % count;

                if (IsKeyPressed(KEY_ENTER)) {
                    StartLevelByIndex(levelSelection, currentLevelIndex, game, currentLevelPath, currentScreen, levelErrorMessage);
                }
            }
        } else if (currentScreen == Screen::SKINS) {
            if (IsKeyPressed(KEY_DOWN)) NextSkin();
            if (IsKeyPressed(KEY_UP)) PrevSkin();
            if (IsKeyPressed(KEY_ESCAPE)) currentScreen = Screen::MENU;
        } else if (currentScreen == Screen::SETTINGS) {
            if (IsKeyPressed(KEY_DOWN)) settingsSelection = (settingsSelection + 1) % 4;
            if (IsKeyPressed(KEY_UP)) settingsSelection = (settingsSelection + 3) % 4;
            if (IsKeyPressed(KEY_ESCAPE)) currentScreen = Screen::MENU;

            if (settingsSelection == 0) {
                if (IsKeyPressed(KEY_LEFT)) {
                    ChangeSfxVolume(-0.1f);
                    PlaySfx(SoundEffect::STEP);
                }
                if (IsKeyPressed(KEY_RIGHT)) {
                    ChangeSfxVolume(0.1f);
                    PlaySfx(SoundEffect::STEP);
                }
            } else if (settingsSelection == 1) {
                if (IsKeyPressed(KEY_LEFT)) ChangeMusicVolume(-0.1f);
                if (IsKeyPressed(KEY_RIGHT)) ChangeMusicVolume(0.1f);
            } else if (settingsSelection == 2) {
                if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_ENTER)) {
                    fullscreen = !fullscreen;
                    SetFullscreenMode(fullscreen);
                }
            } else if (settingsSelection == 3) {
                if (IsKeyPressed(KEY_ENTER)) {
                    currentScreen = Screen::CONTROLS;
                }
            }
        } else if (currentScreen == Screen::CONTROLS) {
            if (IsKeyPressed(KEY_ESCAPE)) {
                currentScreen = Screen::SETTINGS;
            }
        } else if (currentScreen == Screen::GAME && game) {
            if (IsKeyPressed(KEY_ESCAPE)) {
                StopWinSfx();
                SetMusicPlaying(false);
                currentScreen = Screen::MENU;
            }
            if (IsKeyPressed(KEY_R)) {
                StopWinSfx();
                game->reset();
            }

            if (!game->isSolved()) {
                if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))    HandlePlayerMove(*game, 0, -1);
                if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))  HandlePlayerMove(*game, 0, 1);
                if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A))  HandlePlayerMove(*game, -1, 0);
                if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) HandlePlayerMove(*game, 1, 0);
            } else {
                int currentMoves = game->moves();
                auto it = bestScores.find(currentLevelPath);
                if (it == bestScores.end() || currentMoves < it->second) {
                    SaveScore(currentLevelPath, currentMoves);
                }

                bool hasNextLevel = (currentLevelIndex >= 0 &&
                                     currentLevelIndex + 1 < static_cast<int>(levelPaths.size()));

                if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_N)) {
                    if (hasNextLevel) {
                        levelSelection = currentLevelIndex + 1;
                        if (!StartLevelByIndex(currentLevelIndex + 1, currentLevelIndex, game, currentLevelPath, currentScreen, levelErrorMessage)) {
                            StopWinSfx();
                            SetMusicPlaying(false);
                            currentScreen = Screen::LEVELS;
                        }
                    } else {
                        StopWinSfx();
                        SetMusicPlaying(false);
                        currentScreen = Screen::LEVELS;
                    }
                } else if (IsKeyPressed(KEY_SPACE)) {
                    StopWinSfx();
                    SetMusicPlaying(false);
                    currentScreen = Screen::LEVELS;
                }
            }
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        if (currentScreen == Screen::MENU) {
            DrawMenu(menuSelection);
        } else if (currentScreen == Screen::LEVELS) {
            DrawLevels(levelPaths, bestScores, levelSelection, levelErrorMessage);
        } else if (currentScreen == Screen::SKINS) {
            DrawSkins();
        } else if (currentScreen == Screen::SETTINGS) {
            DrawSettings(settingsSelection, GetSfxVolume(), GetMusicVolumeLevel(), fullscreen);
        } else if (currentScreen == Screen::CONTROLS) {
            DrawControls();
        } else if (currentScreen == Screen::GAME && game) {
            bool hasNextLevel = (currentLevelIndex >= 0 &&
                                 currentLevelIndex + 1 < static_cast<int>(levelPaths.size()));
            DrawGame(*game, currentLevelPath, bestScores, hasNextLevel);
        }

        EndDrawing();
    }

    CloseAudioSystem();
    CloseWindow();
    return 0;
}