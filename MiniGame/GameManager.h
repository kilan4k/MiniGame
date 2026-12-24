#pragma once
#include "Enemy.h"
#include "functions.h"
#include "Player.h"
#include "Weapon.h"
#include <string>
#include <vector>
#include <memory>


class SaveManager;
enum class DifficultyLevel {
    EASY,
    MEDIUM,
    HARD
};

struct LoadingStats {
    std::vector<int> inventory;
    int currentWeaponId;
    int armor;
    int level;
    float maxHp;
    float hp;
    int playerXp;
    int money;
    int kills;
    std::string name;
    std::string difficultyName;
    bool isLoadingOk;
};

struct DifficultyConfig {
    float healCostMultiplier = 1.0f;
    float enemyHpMultiplier = 1.0f;
    short easyEnemyChance = 75;
    short medEnemyChance = 18;
    short hardEnemyChance = 7;
    int easyNum = 0;
    int medNum = 0;
    int hardNum = 0;
    std::string difficultyName = "";
    DifficultyLevel currentDifficulty = DifficultyLevel::MEDIUM;
};
inline constexpr DifficultyConfig EASY_CONFIG = {
    .healCostMultiplier = 0.8f,
    .enemyHpMultiplier = 0.8f,
    .easyEnemyChance = 87,
    .medEnemyChance = 12,
    .hardEnemyChance = 1,
    .difficultyName = "Easy",
    .currentDifficulty = DifficultyLevel::EASY
};
inline constexpr DifficultyConfig MEDIUM_CONFIG = {
    .healCostMultiplier = 1.0f,
    .enemyHpMultiplier = 1.0f,
    .easyEnemyChance = 75,
    .medEnemyChance = 18,
    .hardEnemyChance = 7,
    .difficultyName = "Medium",
    .currentDifficulty = DifficultyLevel::MEDIUM
};
inline constexpr DifficultyConfig HARD_CONFIG = {
    .healCostMultiplier = 1.2f,
    .enemyHpMultiplier = 1.2f,
    .easyEnemyChance = 50,
    .medEnemyChance = 35,
    .hardEnemyChance = 15,
    .difficultyName = "Hard",
    .currentDifficulty = DifficultyLevel::HARD
};


class GameManager
{
private:
    std::vector<Enemy> enemies;
    std::vector<Weapon> weapons;
    std::vector<Player> players;
	std::unique_ptr<Player> myPlayer = nullptr;

    
    DifficultyConfig currentConfig = MEDIUM_CONFIG;

    bool declareData();
public:
   


    GameManager();
    ~GameManager();
    void run();
    void quit();

    DifficultyLevel getDifficulty()const;
    void setDifficulty(DifficultyLevel difficulty);
    void battleSystem();
    std::unique_ptr<Enemy> getRandomEnemy()const;
    void playerCreation();
    void printEnemyCatalogue()const;
    void printWeaponCatalogue()const;
    void printPlayerStats()const;
    void printPlayerStats(const Player& player)const;
    void inventorySystem();
    void openShop();
    void armorShop();
    void chooseDifficulty();
    bool loadData(SaveManager& save);
    Weapon* getWeaponById(int id);
    void updateEnemyCounts();
};

