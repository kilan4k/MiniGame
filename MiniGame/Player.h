#pragma once
#include <set>
#include <vector>
#include <compare>
#include <utility>
#include <string>
#include "Character.h"
class Weapon;
	

class Player : public Character
{
private:
	Weapon* currentWeapon=nullptr;
	std::set<int> inventory = {};
	int level=0;
	int playerXp = 0;
	int kills = 0;
	
	static constexpr float BASE_HEAL_COST = 0.25f;
	static constexpr float HEAL_COST_PER_LVL = 0.02f;

	constexpr float getMaxHpFormula(int level) const {
		return 90.0f + ((level * 10.0f) * 1.1f);
	}

	constexpr int getLevelXpFormula()const {
		return static_cast<int>(10 * level * 1.25);
	}

	int xpToNextLvl = getLevelXpFormula();

public:
	Player() = default;
	bool operator==(const Player& other)const {
		return name == other.name;
	}

	Player(int level, int money, Weapon* currentWeapon, short armor, std::string name); 
	std::pair<int, int>CalculateDamage()const;
	int TakeDamage(int damage);
	void Attack(class Enemy& target);
	void AddXp(int amount);
	void HealPlayer(float healCostMultiplier);
	int getMinDamage()const override;
	int getMaxDamage()const override;
	short getCritChance()const override;
	int getArmorPrice(short armorClass)const;


	const std::set<int>& getInventory() const;
	std::set<int>& getInventory();

	void addWeaponToInventory(int id);
	void setName(std::string sName);Weapon* getCurrentWeapon()const;
	void setCurrentWeapon(Weapon* weapon);
	int getLevel()const;
	void setLevel(int num);
	int getPlayerXp()const;
	int getXpToNextLvl()const;
	int getMoney()const;
	void addMoney(int num);
	void setMoney(int num);
	void spendMoney(int num);
	int getKills()const;
	void addKills(int num);

};

constexpr double armorClassFormula(short armor) {
	return static_cast<double>(armor) / 5.0;
}