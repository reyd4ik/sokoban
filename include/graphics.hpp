#pragma once
#include <raylib.h>
#include <string>
#include <vector>
#include <map>
#include "game.hpp"

enum class Screen { MENU, LEVELS, SKINS, SETTINGS, CONTROLS, GAME };

struct Skin {
    Color playerColor;
    Color wallColor;
    Color boxColor;
    Color goalColor;
    std::string name;
};

int GetSkinsCount();
int GetCurrentSkinIndex();
const Skin& GetCurrentSkin();
void NextSkin();
void PrevSkin();

void DrawMenu(int menuSelection);
void DrawLevels(const std::vector<std::string>& levelPaths,const std::map<std::string, int>& bestScores,int levelSelection,const std::string& errorMessage);
void DrawSkins();
void DrawSettings(int settingsSelection,float sfxVolume,float musicVolume,bool fullscreen);
void DrawControls();
void DrawGame(const Game& game,const std::string& currentLevelPath,const std::map<std::string, int>& bestScores,bool hasNextLevel);