#include "Character.h"

Character::Character(short armor, int money, float maxHp, std::string name) 
	:
	armor(armor),
	money(money),
	maxHp(maxHp),
	hp(maxHp),
	name(name)
{}



bool Character::isAlive()const { // Checking if Character's alive
	return hp > 0;
}

float Character::getHp()const { return hp; }
float Character::getMaxHp()const { return maxHp; }


void Character::setHp(int num) { hp = num; }
void Character::setMaxHp(int num) { maxHp = num; }
std::string Character::getName()const { return name; }

short Character::getArmor()const { return armor; }
void Character::setArmor(short num) { armor = num; }