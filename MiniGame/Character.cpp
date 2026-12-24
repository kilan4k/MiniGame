#include "Character.h"
#include "functions.h"
#include <cmath>
#include <iostream>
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

std::pair<int, int> Character::CalculateDamage()const {
	int baseDamage = getRandomNumber(getMinDamage(), getMaxDamage());
	bool getCrit = getRandomNumber(1, 100) < getCritChance();
	//cout << "Random Damage got: " << damage<<"\n";
	int finalDamage = getCrit ? round((float)baseDamage * 1.5) : baseDamage; // damage after crit + 50% 
	//cout << "Damage after critChance: " << damage<<"\n";
	return { finalDamage,baseDamage };
}
int Character::TakeDamage(int damage) {
	damage = armor <= 4 ? damage - damage * (armorClassFormula(armor)) : damage - damage * 4.0 / 5.0; // Damage reduces if there's armor. Can't be armor class greater than 4 tho
	//cout << "Damage after armor: " << damage << "\n"; 
	hp -= damage < hp ? damage : hp; // if dmg is greater than hp then u cry man
	return damage;
}



float Character::getHp()const { return hp; }
float Character::getMaxHp()const { return maxHp; }


void Character::setHp(int num) { hp = num; }
void Character::setMaxHp(int num) { maxHp = num; }
std::string Character::getName()const { return name; }

short Character::getArmor()const { return armor; }
void Character::setArmor(short num) { armor = num; }


void Character::Attack(Character& target) {
	if (hp > 0) {

		std::cout << "\n-------------------------------------------";
		auto damageData = CalculateDamage();
		int afterCritDamage = damageData.first;
		int baseDamage = damageData.second;
		bool isCrit = afterCritDamage > baseDamage; // if final damage > base damage => its a crit
		int finalDamage = target.TakeDamage(afterCritDamage);
		int blockedDamage = afterCritDamage - finalDamage;
		std::cout << "\n[COMBAT, "<< toUpperString(getRoleName())<<"'S TURN] "<< getRoleName()<<" " << name << " attacks " << target.getName() << "\n";

		std::cout << "--> Base damage: " << baseDamage << "\n";
		if (isCrit) std::cout << "[CRITICAL DAMAGE]\n--> Damage after crit: " << afterCritDamage << "\n";
		if (blockedDamage > 0) {
			std::cout << "--> " << target.getName() << "'s armor (" << target.getArmor() << " class) blocked " << blockedDamage << " damage.\n";
		}
		std::cout << "--> Result: Dealt " << finalDamage << " damage leaving "<<toLowerString(target.getRoleName())<<" with " << target.getHp() << " HP.";
		std::cout << "\n-------------------------------------------\n\n";
	}
}