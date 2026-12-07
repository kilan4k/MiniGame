#pragma once
#include <vector>
#include <nlohmann/json.hpp>
class Weapon;
class Player;
enum class DifficultyLevel;
struct DifficultyConfig;
struct LoadingStats;

class SaveManager

{
private:


public:
	const bool Save(const Player& player, 
		const DifficultyConfig& difficultyConf);
	
	LoadingStats Load();



};

