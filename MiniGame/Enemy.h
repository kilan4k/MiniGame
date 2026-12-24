#pragma once
#include <string>
#include <utility>
#include "Character.h"
enum class DifficultyLevel;

class Enemy : public Character
{
private:
	int id;
	int minDamage;
	int maxDamage;
	short critChance;
	int xpReward;
	DifficultyLevel difficulty;
public:
	Enemy();
	Enemy(int id, std::string name, float maxHp, int minDamage, int maxDamage, short critChance, short armor,int money,int xpReward, DifficultyLevel difficulty);
	const int getId()const;

	int getMinDamage()const override;
	int getMaxDamage()const override;
	short getCritChance()const override;
	std::string getRoleName()const override;
	int getMoney()const;
	int getXpReward()const;
	DifficultyLevel getDifficulty()const;
};

