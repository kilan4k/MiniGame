#include "Enemy.h"
#include "Player.h"
#include "functions.h"
#include <cstdlib>
#include <cmath>
#include <string>
#include <iostream>
using std::cout, std::cin, std::string, std::endl;

Enemy::Enemy() {
	name = "nullEnemy";
	hp = 1;
	maxHp= 1;
	minDamage = 1;
	maxDamage = 1;
	critChance = 0;
	armor = 0;
	money = 1;
}
Enemy::Enemy(int id, string name, float maxHp, int minDamage, int maxDamage, short critChance, short armor, int money, int xpReward, DifficultyLevel difficulty)
	:
	Character(armor, money, maxHp, name),
	id(id), minDamage(minDamage),maxDamage(maxDamage),critChance(critChance), xpReward(xpReward), difficulty(difficulty)
{}
const int Enemy::getId()const {
	return id;
}
int Enemy::getMinDamage()const { return minDamage; }
int Enemy::getMaxDamage()const { return maxDamage; }
short Enemy::getCritChance()const { return critChance; }
std::string Enemy::getRoleName()const { return "Enemy"; }

int Enemy::getMoney()const { return money; }
int Enemy::getXpReward()const {
	return xpReward;}
DifficultyLevel Enemy::getDifficulty()const {
	return difficulty;
}