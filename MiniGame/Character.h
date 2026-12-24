#pragma once
#include <string>
#include <utility>
class Character
{

protected:
	short armor = 0;
	int money = 0;
	float maxHp = 100;
	float hp = 100;
	std::string name = "";
	Character() = default;
	Character(short armor, int money, float maxHp, std::string name);
	
public:
	virtual ~Character() = default;

	static constexpr double armorClassFormula(short armor) {
		return static_cast<double>(armor) / 5.0;
	}

	bool isAlive()const;
	std::pair<int, int>CalculateDamage()const;
	int TakeDamage(int damage);
	float getHp()const;
	float getMaxHp()const;
	void setHp(int num);
	void setMaxHp(int num);
	std::string getName()const;
	short getArmor()const;
	void setArmor(short num);

	virtual int getMinDamage()const = 0;
	virtual int getMaxDamage()const = 0;
	virtual short getCritChance()const = 0;
	virtual std::string getRoleName()const = 0;

	void Attack(Character& target);


};

