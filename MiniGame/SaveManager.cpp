#include "SaveManager.h"
#include "GameManager.h"
#include "Player.h"
#include "Weapon.h"
#include "functions.h"
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>


using json = nlohmann::json;

const bool SaveManager::Save(const Player& player,
	const DifficultyConfig& difficultyConf) {
	json saveJson = json::object();
	std::ofstream writeJsonFile("Data/Save.json");

	//inventory saving
	json inventoryArray = json::array();
	for (int id : player.getInventory()) {
		inventoryArray.push_back(id);
	}

	saveJson["inventory"] = inventoryArray;

	//Difficulty saving
	saveJson["difficulty"] = toLowerString(difficultyConf.difficultyName);

	//Player attributes saving
	saveJson["player"]["currentWeaponId"] = player.getCurrentWeapon()->getId();
	saveJson["player"]["armor"] = player.getArmor();
	saveJson["player"]["level"] = player.getLevel();
	saveJson["player"]["maxHp"] = player.getMaxHp();
	saveJson["player"]["hp"] = player.getHp();
	saveJson["player"]["playerXp"] = player.getPlayerXp();
	saveJson["player"]["money"] = player.getMoney();
	saveJson["player"]["kills"] = player.getKills();
	saveJson["player"]["name"] = player.getName();

	if (writeJsonFile.is_open()) {
		writeJsonFile << saveJson.dump(4);
	}
	else {
		std::cerr << "Error: could not open Enemies.json\n";
		return false;
	}

	return true;
}


LoadingStats SaveManager::Load() {
	std::ifstream readJsonFile("Data/Save.json");
	json loadJson;
	if (readJsonFile.is_open()) {
		try {
		loadJson = json::parse(readJsonFile);
		}
		catch (const json::parse_error& e) {
			std::cerr << "JSON enemy parsing error: " << e.what() << "\n";
			return {.isLoadingOk=false};
		}
		if (loadJson.contains("difficulty") && 
			loadJson.contains("inventory") && 
			loadJson["inventory"].is_array() && 
			loadJson.contains("player")) {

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
			std::string difficulty;
			bool isLoadingOk = true;


			//inventory loading
			for (const int weaponId : loadJson["inventory"]) {
				inventory.emplace_back(weaponId);
			}
			//difficulty config loading
			/*
			if (loadJson["difficulty"] == "easy")
				difficulty = EASY_CONFIG;
			else if (loadJson["difficulty"] == "medium")
				difficulty = MEDIUM_CONFIG;
			else if (loadJson["difficulty"] == "hard")
				difficulty = HARD_CONFIG;
			else {
				std::cerr << "Loading config Error\n";
				return { .isLoadingOk = false };
			}
			*/

			

			//player loading
			armor = loadJson["player"]["armor"].get<int>();
			currentWeaponId = loadJson["player"]["currentWeaponId"].get<int>();
			hp = loadJson["player"]["hp"].get <float> ();
			kills = loadJson["player"]["kills"].get<int>();
			level = loadJson["player"]["level"].get<int>();
			maxHp=loadJson["player"]["maxHp"].get<float>();
			money=loadJson["player"]["money"].get<int>();
			name=loadJson["player"]["name"].get<std::string>();
			difficulty = loadJson["difficulty"].get<std::string>();
			playerXp=loadJson["player"]["playerXp"].get<int>();


			return {
				.inventory = inventory,
				.currentWeaponId = currentWeaponId,
				.armor = armor,
				.level = level,
				.maxHp = maxHp,
				.hp = hp,
				.playerXp = playerXp,
				.money = money,
				.kills = kills,
				.name = name,
				.difficultyName = difficulty,
				.isLoadingOk = true 
			};
		}
	}
	else {
		std::cerr << "Error: could not open Enemies.json\n";
		return { .isLoadingOk = false };
	}


	return {.isLoadingOk = true};
}