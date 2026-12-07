#include "GameManager.h"
#include "Enemy.h"
#include "functions.h"
#include "Player.h"
#include "Weapon.h"
#include "SaveManager.h"
#include <vector>
#include <cstdlib>
#include <string>
#include <iostream>
#include <random>
#include <limits>
#include <utility>
#include <memory>
#include <fstream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;
using std::cout, std::cin, std::string, std::endl, std::vector, std::array;

GameManager::GameManager() {}
GameManager::~GameManager() {}

DifficultyLevel GameManager::getDifficulty()const {
    return currentConfig.currentDifficulty;
}
void GameManager::setDifficulty(DifficultyLevel difficulty) {
    currentConfig.currentDifficulty = difficulty;
}
bool GameManager::declareData() {
   //Declaring data here

   //Opening and reading enemies data from JSON file
    std::ifstream enemyJsonFile("Data/Enemies.json");
    if (!enemyJsonFile.is_open()) { //Checking if there's an error in opening
        std::cerr << "Error: could not open Enemies.json\n";
        return false;
    }
    else {
        json enemiesData;
        try {
            enemiesData = json::parse(enemyJsonFile); // Trying to parse file to json object
        } 
        catch (const json::parse_error& e) {
            std::cerr << "JSON enemy parsing error: " << e.what() << "\n";
            return false;
        }
        // Now checking if json file has right stuff inside so then we start getting data
        if (enemiesData.is_object() && enemiesData.contains("enemies") && enemiesData["enemies"].is_array())
        {
            for (const auto& enemyData : enemiesData["enemies"]) { // loop in json array
                std::string difficultyText = enemyData["difficulty"].get<std::string>();
                DifficultyLevel difficulty; 
                // in json difficulty is string, in MINIGAME DifficultyLevel is enum class so we're converting it
                if (difficultyText == "easy")
                    difficulty = DifficultyLevel::EASY;
                else if (difficultyText == "medium")
                    difficulty = DifficultyLevel::MEDIUM;
                else if (difficultyText == "hard")
                    difficulty = DifficultyLevel::HARD;
                else {
                    std::cerr << "Error: Unknown difficulty level in Enemies.json\n";
                    continue;
                }
                // now we get values by keys in json and add it in the vector as Enemy class so that we call enemy constructor 
                enemies.emplace_back(
                    enemyData["id"].get<int>(),
                    enemyData["name"].get<std::string>(),
                    enemyData["defaultHp"].get<int>(),
                    enemyData["minDamage"].get<int>(),
                    enemyData["maxDamage"].get<int>(),
                    enemyData["critChance"].get<int>(),
                    enemyData["armor"].get<int>(),
                    enemyData["money"].get<int>(),
                    enemyData["xpReward"].get<int>(),
                    difficulty
                );
            }
            enemyJsonFile.close();
        }
        else {
            std::cerr << "JSON enemy error: " << "\n";
            return false;
        }


    }
    //Opening and reading weapons data from JSON file
    std::ifstream weaponJsonFile("Data/Weapons.json");

    if (!weaponJsonFile.is_open()) { //Checking if there's an error in opening
        std::cerr << "Error: Could not open Weapons.json\n";
        return false;
    }
    else {
        json weaponsData;
        try {
            weaponsData = json::parse(weaponJsonFile);// Trying to parse file to json object
        }
        catch (const json::parse_error& e) {
            std::cerr << "JSON weapon parsing error: " << e.what() << "\n";
            return false;
        }
        // Now checking if json file has right stuff inside so then we start getting data
        if (weaponsData.is_object() && weaponsData.contains("weapons") && weaponsData["weapons"].is_array()) {
            // now we get values by keys in json and add it in the vector as Weapon class so that we call weapon constructor 
            for (const auto& weaponData : weaponsData["weapons"]) {
                weapons.emplace_back(
                    weaponData["id"].get<int>(),
                    weaponData["name"].get<std::string>(),
                    weaponData["minDamage"].get<int>(),
                    weaponData["maxDamage"].get<int>(),
                    weaponData["critChance"].get<int>(),
                    weaponData["price"].get<int>(),
                    weaponData["lvlRequired"].get<int>()
                );
            }
        }
        else {
            std::cerr << "JSON enemy error: " << "\n";
            return false;
        }
        weaponJsonFile.close();
    }







    
    /*
    // legacy code
    Enemy rat = Enemy(EnemyIndex::Rat,"Rat", 25*currentConfig.enemyHpMultiplier, 5, 10, 10, 0, 10, 10, DifficultyLevel::EASY); // 0
    Enemy spider = Enemy(EnemyIndex::Spider, "Spider", 50 * currentConfig.enemyHpMultiplier, 15, 25, 50, 0, 20, 20, DifficultyLevel::EASY);// 1
    Enemy rogue = Enemy(EnemyIndex::Rogue, "Rogue", 75 * currentConfig.enemyHpMultiplier, 25, 35, 15, 0, 20, 20, DifficultyLevel::EASY);// 2
    Enemy skeleton = Enemy(EnemyIndex::Skeleton, "Skeleton", 75 * currentConfig.enemyHpMultiplier, 20, 30, 60, 0, 30, 30, DifficultyLevel::EASY);// 3
    Enemy zombie = Enemy(EnemyIndex::Zombie, "Zombie", 100 * currentConfig.enemyHpMultiplier, 20, 30, 15, 1, 30, 30, DifficultyLevel::EASY);// 4
    Enemy goblin = Enemy(EnemyIndex::Goblin, "Goblin", 75 * currentConfig.enemyHpMultiplier, 30, 40, 10, 0, 50, 30, DifficultyLevel::EASY);// 5
    Enemy barbarian = Enemy(EnemyIndex::Barbarian, "Barbarian", 100 * currentConfig.enemyHpMultiplier, 20, 40, 5, 1, 60, 50, DifficultyLevel::MEDIUM);// 6
    Enemy bear = Enemy(EnemyIndex::Bear, "Bear", 75 * currentConfig.enemyHpMultiplier, 40, 70, 25, 2, 105, 75, DifficultyLevel::MEDIUM);// 7
    Enemy juggernaut = Enemy(EnemyIndex::Juggernaut, "Juggernaut", 250 * currentConfig.enemyHpMultiplier, 15, 20, 10, 3, 100, 100, DifficultyLevel::MEDIUM);// 8
    Enemy knight = Enemy(EnemyIndex::Knight, "Knight", 150 * currentConfig.enemyHpMultiplier, 40, 65, 25, 2, 150, 100, DifficultyLevel::HARD);// 9
    Enemy dragon = Enemy(EnemyIndex::Dragon, "Dragon", 300 * currentConfig.enemyHpMultiplier, 30, 60, 35, 1, 200, 120, DifficultyLevel::HARD);// 10
    Enemy demon = Enemy(EnemyIndex::Demon, "Demon", 400 * currentConfig.enemyHpMultiplier, 60, 100, 40, 1, 240, 200, DifficultyLevel::HARD);// 11
    enemies = { rat, spider, rogue, skeleton, zombie, goblin, barbarian, bear, juggernaut, knight, dragon, demon };

    //Weapon types
    Weapon fists = Weapon(WeaponId::Fists,"Fists", 10, 20, 5, 0, 0, false); //0
    Weapon knife = Weapon(WeaponId::Knife,"Knife", 20, 30, 5, 25, 1, false);//1
    Weapon machete = Weapon(WeaponId::Machete, "Machete", 25, 35, 10, 85, 6, false);//2
    Weapon axe = Weapon(WeaponId::Axe, "Axe", 35, 45, 35, 150, 7, false);//3
    Weapon hammer = Weapon(WeaponId::Hammer, "Hammer", 20, 40, 33, 95, 7, false);//4
    Weapon sword = Weapon(WeaponId::Sword, "Sword", 40, 55, 25, 200, 10, false);//5
    Weapon bow = Weapon(WeaponId::Bow, "Bow", 25, 60, 65, 250, 15, false);//6
    Weapon katana = Weapon(WeaponId::Katana, "Katana", 50, 75, 50, 400, 20, false);//7
    Weapon shotgun = Weapon(WeaponId::Shotgun, "Shotgun", 30, 90, 1, 600, 25, false);//8
    Weapon firestf = Weapon(WeaponId::FireStaff, "Fire staff", 50, 70, 50, 750, 25, false);//9
    Weapon lightsaber = Weapon(WeaponId::LightSaber, "Light Saber", 67, 80, 25, 800, 25, false);//10
    Weapon deadlystf = Weapon(WeaponId::DeadStaff, "Deadly staff", 50, 200, 67, 1500, 50, false);//11

    weapons = { fists, knife, machete, axe, hammer, sword, bow, katana, shotgun, firestf, lightsaber, deadlystf };

    */
    //Player types
    Player empty = Player(1, 0, getWeaponById(1), 0, "New character");
    Player bandit = Player(1, 50, getWeaponById(2), 0, "Bandit");
    Player punchman = Player(1, 0, getWeaponById(1), 1, "Punchman");
    Player archer = Player(1, 0, getWeaponById(7), 0, "Archer");
    Player lumberjack = Player(1, 0, getWeaponById(4), 0, "Lumberjack");
    Player robber = Player(1, 100, getWeaponById(1), 0, "Robber");

    players = { empty, bandit, punchman, archer, lumberjack, robber };

    return true;
    /*
        cout << currentConfig.easyNum << "\n";
        cout << currentConfig.medNum << "\n";
        cout << currentConfig.hardNum << "\n";
        */
}
void GameManager::playerCreation() {
    // creating player's character
    cout << "\n==================================================\n";
    cout << "           WELCOME TO CHARACTER CREATOR";
    cout << "\n==================================================\n";
    bool hasChosen = false;
    char choice;
    string cName;
    string nickname;
    while (!hasChosen) { //we'll be asking everytime till user chooses a character

        cout << "You can choose any of these characters: \n\n";
        {
            cout << "-------------------------------------------\n";
            int i = 1;
            for (const auto& character : players) { // showing every character
                cout << i++ << ". " << character.getName() << "\n";
            }
            cout << "-------------------------------------------\n";
        }

        cout << "\nEnter '1' to choose a character\nEnter '2' to show stats for each character\n";
        cin >> choice;
        clearInput();
        switch (choice) {
        case '1':
            cout << "\n--------------------------------------------------\n";
            cout << "Which of available characters you would like to choose?";
            cout << "\n--------------------------------------------------\n";
            cout << "\nEnter its name or its number: ";
            std::getline(cin >> std::ws, cName);
            {
                int i = 1;
                for (const auto& character : players) {
                    string indexStr = std::to_string(i++);
                    if ((toLowerString(character.getName()) == toLowerString(cName)) || (indexStr == cName)) { // checking if user's input equals any name of a character
                        hasChosen = true;
                        cout << "\nExcellent choice!\n\n======You have successfully chosen a character called " << character.getName() << ".======\n\nNow enter your nickname: ";
                        std::getline(cin >> std::ws, nickname);

                        cout << "Welcome to this dangerous world, " << nickname << " and I wish you good luck on this journey!\n\n";
                        myPlayer = std::make_unique<Player>(character.getLevel(), character.getMoney(), character.getCurrentWeapon(), character.getArmor(), nickname);
                        myPlayer->getCurrentWeapon()->setIsBought(true);
                        myPlayer->addWeaponToInventory(character.getCurrentWeapon()->getId());
                        std::cout << "-------------------------------------------\n";
                        break;
                    }

                }
            }
            if (!hasChosen) {
                cout << "\nError! Try again.\n"; // Error in case user inputs some dumb stuff
            }
            break;
        case '2':
            for (const auto& character : players) {
                printPlayerStats(character);// if user asks to show stats we show him stats for every character
            }
            break;
        default:
            cout << "\nError! Try again.\n";
            break;
        }

    }
    std::cout << "-------------------------------------------\n";
}
void GameManager::run() {
    chooseDifficulty();
    if (!declareData()) { // if there is any error when we declared data then we end the program
        return;
    }
    playerCreation();
    cout << "[BONUS FOR PLAYING]\n";
    cout << "Adding 100$\n";
    myPlayer->addMoney(100);
    bool LeavingGame = false;
    while (!LeavingGame) {
        if (myPlayer->getHp() <= 0) { LeavingGame = true; break; }

        {
            cout << "\n==================================================\n";
            cout << "                    GAME MENU";
            cout << "\n==================================================\n";
        }//console output
        char choice;
        SaveManager save;
        cout << "\n-------------------------------------------\n";
        cout << "Type '1' to battle\nType '2' to open shop menu\nType 'P' to print player's stats\nType 'H' to open heal menu\nType 'I' to open inventory\nType 'A' to open armor shop\nType 'E' to show every enemy stat in game\nType 'S' to save the game\nType 'L' to load the game progress\nType 'Q' to quit the game";
        cout << "\n-------------------------------------------\n";
        cin >> choice;
        clearInput();
        //cout << toupper(choice);
        switch (toupper(choice)) {
        case '1': battleSystem();
            break;
        case '2': openShop();
            break;
        case 'P': printPlayerStats();
            break;
        case 'H': myPlayer->HealPlayer(currentConfig.healCostMultiplier);
            break;
        case 'I': inventorySystem();
            break;
        case 'A': armorShop();
            break;
        case 'E': printEnemyCatalogue();
            break;
        case 'Q': LeavingGame = true;
            break;
        case 'S': 
            if (!save.Save(*myPlayer, currentConfig)) {
                std::cerr << "Error: could not save progress\n";
                continue;
            }
            break;
        case 'L':
            if (!loadData(save)) {
                std::cerr << "Error: could not load progress\n";
                continue;
            }
            
            break;
        default:
            cout << "Error! Try again!\n";
            break;
        }


    }
}
void GameManager::quit() {
    cout << "\n[GAME ENDS]\n\n";
    clearInput();
    cin.get();
}
void GameManager::battleSystem() {
    cout << "\n\n==================================================\n";
    cout << "                    BATTLE MENU";
    cout << "\n==================================================\n";
    char choice;
    constexpr short fleeingChance = 75;
    bool fleeing = false;
    bool isLeaving = false;
    bool choiceMade = false;

    while (!choiceMade) {
        cout << "\n-------------------------------------------\n";
        cout << "Type 'Y' if you agree to fight;\nType 'N' if you want to escape;\nType 'R' to show battle rules:\n";
        cout << "-------------------------------------------\n";
        cin >> choice;
        clearInput();
        switch (toupper(choice)) {
        case 'Y':
            choiceMade = true;
            break;
        case 'N':
            cout << "Leaving this menu...";
            choiceMade = true;
            isLeaving = true;
            cout << "\n-------------------------------------------\n\n\n";
            return;
        case 'R':
            cout << "\n\n-------------------------------------------\n";
            cout << "Battle rules:\n";
            cout << "Every turn player and enemy attack each other only one time\nPlayer attacks enemy first, then enemy attacks.\nit only works otherwise if you try to flee away and fails.\nFlee chance = " << fleeingChance << "%";
            break;
        default:
            cout << "Error! Try again!";
            break;
        }
    }
    cout << "-------------------------------------------\n";
    std::unique_ptr<Enemy> enemy = getRandomEnemy();
    enemy->setMaxHp(enemy->getMaxHp()*currentConfig.enemyHpMultiplier);
    enemy->setHp(enemy->getMaxHp());
    cout << "\nYour enemy is " << enemy->getName() << "\n";
    while (!isLeaving) {
        choice = ' ';
        choiceMade = false;

        if (fleeing) {
            int randChecking = getRandomNumber(1, 100);
            //cout << randChecking;
            if (randChecking <= fleeingChance) {
                cout << "\nYou've successfully fleed the battle!\n";
                isLeaving = true;
                break;
            }
            else {
                cout << "\nYou failed to flee! Now " << enemy->getName() << " will attack you first!\n";
                fleeing = false;
                enemy->Attack(*myPlayer);
                myPlayer->Attack(*enemy);
            }
        }
        else {
            myPlayer->Attack(*enemy);
            enemy->Attack(*myPlayer);
        }
        if (myPlayer->getHp() <= 0) {
            isLeaving = true;
            break;
        }
        if (enemy->getHp() <= 0) {
            isLeaving = true;
            break;
        }
        while (!choiceMade) {
            cout << "-------------------------------------------\n";
            cout << "Type 'Y' if you want to continue the fight\nType 'N' if you want to try to flee with " << fleeingChance << "% chance\n";
            cout << "-------------------------------------------\n";
            cin >> choice;
            clearInput();
            if (toupper(choice) == 'Y') {
                choiceMade = true;
                continue;
            }
            else if (toupper(choice) == 'N') {
                fleeing = true;
                choiceMade = true;
                continue;
            }
            else {
                cout << "Error! Wrong input!\n";
            }
        }
    }
    if (myPlayer->getHp() <= 0) {
        cout << "YOU DIED\n";
        cout << myPlayer->getName() << " was defeated.\n\n";

    }
    if (enemy != nullptr) {
        if (enemy->getHp() <= 0) {
            cout << "YOU WON\n";
            cout << enemy->getName() << " was defeated.\n\n";
            cout << "You get " << enemy->getXpReward() << "xp\nYou get " << enemy->getMoney() << "$\n";
            myPlayer->addMoney((enemy->getMoney()) * (myPlayer->getLevel() * 7 + 100) / 100);
            myPlayer->AddXp((enemy->getXpReward()) * (myPlayer->getLevel() * 5 + 100) / 100);
            myPlayer->addKills(1);
        }
    }
    cout << "\n-------------------------------------------\n\n\n";
}
std::unique_ptr<Enemy> GameManager::getRandomEnemy()const {

    short randDifficulty = getRandomNumber(1, 100);

    const short RAND_EASY_PERC = currentConfig.easyEnemyChance; // from 0 to 100 percents of easy chance
    const short RAND_MED_PERC = currentConfig.easyEnemyChance+currentConfig.medEnemyChance; // medium number gap equals easy + med
    const short RAND_HARD_PERC = currentConfig.easyEnemyChance+currentConfig.medEnemyChance+currentConfig.hardEnemyChance; // same way there's hard number gap
    
   /*for (const auto& enemy : enemies) { // finding out number of every diffuclty type for each enemy
        if (enemy.getDifficulty() == DifficultyLevel::EASY) {
            currentConfig.easyNum++;
            currentConfig.medNum++;
            currentConfig.hardNum++;
        }
        else if (enemy.getDifficulty() == DifficultyLevel::NORMAL) {
            currentConfig.medNum++;
            currentConfig.hardNum++;
        }
        else if (enemy.getDifficulty() == DifficultyLevel::HARD) {
            currentConfig.hardNum++;
        }
    }*/ 
    const short MAX_EASY_ENEMY_INDEX= currentConfig.easyNum-1;
    const short MAX_MEDIUM_ENEMY_INDEX = currentConfig.medNum-1;
    const short MAX_HARD_ENEMY_INDEX = currentConfig.hardNum-1;
    if (randDifficulty <= RAND_EASY_PERC) {
        //cout << "EASY ";
        //cout << randDifficulty << "\n";
        int enemyNum = getRandomNumber(0, MAX_EASY_ENEMY_INDEX);
        return std::make_unique<Enemy>(enemies[static_cast<int>( enemyNum)]);
    }
    else if (randDifficulty <= RAND_MED_PERC) {
        //cout << "MEDIUM ";
        //cout << randDifficulty << "\n";
        int enemyNum = getRandomNumber(MAX_EASY_ENEMY_INDEX + 1, MAX_MEDIUM_ENEMY_INDEX);
        return std::make_unique<Enemy>(enemies[static_cast<int>( enemyNum)]);

    }
    else {
        //cout << "HARD ";
        //cout << randDifficulty<<"\n";
        int enemyNum = getRandomNumber(MAX_MEDIUM_ENEMY_INDEX + 1, MAX_HARD_ENEMY_INDEX);
        return std::make_unique<Enemy>( enemies[static_cast<int>(enemyNum)]);
    }
}

void GameManager::printEnemyCatalogue()const { // Printing every enemy in game just so that user knows what to deal with
    cout << "\n\n\n==================================================\n";
    cout << "                   ENEMIES MANUAL";
    cout << "\n==================================================\n";
    {
        int i = 1;
        DifficultyLevel difficultyD;
        string difficultyS;
        float engageChance = 0;
        for (const auto& enemy : enemies) {
            difficultyD = enemy.getDifficulty();
            switch (difficultyD) {
            case DifficultyLevel::EASY:
                difficultyS = "Easy";
                engageChance = static_cast<float>(currentConfig.easyEnemyChance) / static_cast<float>(currentConfig.easyNum);
                break;
            case DifficultyLevel::MEDIUM:
                difficultyS = "Normal";
                engageChance = static_cast<float>(currentConfig.medEnemyChance) / static_cast<float>(currentConfig.medNum);
                break;
            case DifficultyLevel::HARD:
                difficultyS = "Hard";
                engageChance = static_cast<float>(currentConfig.hardEnemyChance) / static_cast<float>(currentConfig.hardNum);
                break;
            default:
                cout << "CRITICAL ERROR!\n";
                break;
            }

            cout << "\n-------------------------------------------\n";
            cout << "| " << i++ << ". " << enemy.getName() << ":\n";
            cout << "| HP: " << enemy.getMaxHp() << "\n";
            cout << "| Basic damage: " << enemy.getMinDamage() << "-" << enemy.getMaxDamage() << "\n";
            cout << "| Critical damage chance: " << enemy.getCritChance() << "%\n";
            cout << "| Armor class: " << enemy.getArmor() << "\n";
            cout << "| Money drop: " << enemy.getMoney() << "$\n";
            cout << "| EXP drop: " << enemy.getXpReward()<<"\n";
            cout << "| Difficulty: " << difficultyS<<"\n";
            cout << "| Engage chance: " << engageChance <<"%";
        }
    }
    cout << "\n-------------------------------------------\n\n\n";
}
void GameManager::printWeaponCatalogue()const { // Printing Weapon catalogue which may also be used as a shop
    {
        cout << "\n\n\n==================================================\n";
        cout << "                    WEAPON STATS";
        cout << "\n==================================================\n";
        int i = 1;
        for (const auto& weapon : weapons) {
            cout << "\n-------------------------------------------\n";
            cout << "| " << i++ << ". " << weapon.getName() << ":\n";
            cout << "| Basic damage: " << weapon.getMinDMG() << "-" << weapon.getMaxDMG() << "\n";
            cout << "| Critical damage chance: " << weapon.getCritChance() << "%\n";
            cout << "| Price: " << weapon.getPrice() << "$\n";
            cout << "| Available on player level: " << weapon.getLvlReq() << "\n";
            if (weapon.getIsBought()) {
                cout << "| You own this weapon";
            }
            else {
                cout << "| You don't own this weapon";
            }

        }
    }
    cout << "\n-------------------------------------------\n\n\n";
}
void GameManager::printPlayerStats()const { // Printing player stats 
    cout << "\n\n\n==================================================\n";
    cout << "                CHARACTER STATS";
    cout << "\n==================================================\n";
    cout << "\n-------------------------------------------\n";
    cout << "| " << myPlayer->getName() << ":\n";
    cout << "| Current HP: " << myPlayer->getHp() << "\n";
    cout << "| Max HP: " << myPlayer->getMaxHp() << "\n";
    cout << "| Level: " << myPlayer->getLevel() << "\n";
    cout << "| Equipped Weapon: " << myPlayer->getCurrentWeapon()->getName()<< "\n";
    cout << "| Damage: " << myPlayer->getMinDamage() << "-" << myPlayer->getMaxDamage() << "\n";
    cout << "| Kills: " << myPlayer->getKills() << "\n";
    cout << "| Armor class: " << myPlayer->getArmor() << "\n";
    cout << "| Money: " << myPlayer->getMoney() << "\n";
    cout << "| XP: " << myPlayer->getPlayerXp() << "\n";
    cout << "| XP required for next level: " << myPlayer->getXpToNextLvl()<<"\n";
    cout << "| Difficulty: " << currentConfig.difficultyName;
    cout << "\n-------------------------------------------\n\n";

}
void GameManager::printPlayerStats(const Player& player)const { // Printing character
    cout << "\n\n\n==================================================\n";
    cout << "                CHARACTER STATS";
    cout << "\n==================================================\n";
    cout << "\n-------------------------------------------\n";
    cout << "| " << player.getName() << ":\n";
    cout << "| Max HP: " << player.getMaxHp() << "\n";
    cout << "| Level: " << player.getLevel() << "\n";
    cout << "| Equipped Weapon: " << player.getCurrentWeapon()->getName() << "\n";
    cout << "| Damage: " << player.getMinDamage() << "-" << player.getMaxDamage() << "\n";
    cout << "| Armor class: " << player.getArmor() << "\n";
    cout << "| Money: " << player.getMoney() << "\n";
    cout << "\n-------------------------------------------\n\n";

}
void GameManager::inventorySystem() {
    cout << "\n\n\n==================================================\n";
    cout << "                CHARACTER INVENTORY";
    cout << "\n==================================================\n";
    string choice;
    bool isLeaving = false;

    while (!isLeaving) {
        cout << "\nYou're in inventory menu.\nType '-1' to leave this menu\nType number of weapon or its name to choose it";
        {
            int i = 1;
            for (const auto& weaponId : myPlayer->getInventory()) {
                cout << "\n-------------------------------------------\n";
                Weapon *weapon = getWeaponById(weaponId);
                cout << i++ << ". " << weapon->getName();
                if (*weapon == *myPlayer->getCurrentWeapon()) {
                    cout << ". This weapon is equipped now!";
                }
                cout << "\n-------------------------------------------\n";
            }

        }
        getline(cin >> std::ws, choice);
        {
            int i = 1;
            bool isFound = false;
            if (choice == "-1") {
                isLeaving = true;
                break;
            }
            else {

                for (const auto& weaponId : myPlayer->getInventory()) {
                    Weapon *weapon = getWeaponById(weaponId);
                    if (toLowerString(choice) == toLowerString(weapon->getName()) or choice == std::to_string(i)) {
                        isFound = true;
                        if (*weapon == *myPlayer->getCurrentWeapon()) {
                            cout << "\n-------------------------------------------\n";
                            cout << "Already equipped.";
                            cout << "\n-------------------------------------------\n";
                        }
                        else {
                            myPlayer->setCurrentWeapon(weapon);
                            cout << "\n-------------------------------------------\n";
                            cout << "Succesffuly equipped " << weapon->getName();
                            cout << "\n-------------------------------------------\n";
                        }
                        break;
                    }
                    i++;
                }
                if (!isFound) {
                    cout << "\n-------------------------------------------\n";
                    cout << "Couldn't find a weapon";
                    cout << "\n-------------------------------------------\n";
                }
            }
        }
    }

    cout << "-------------------------------------------\n";
}

void GameManager::openShop() {
    cout << "\n\n\n==================================================\n";
    cout << "                     WEAPON SHOP";
    cout << "\n==================================================\n";
    string choice;
    int numChoice;
    bool isLeaving = false;
    cout << "Welcome to the shop, here you can examine every weapons' statistics or buy new weapon\n";
    while (!isLeaving) {
        cout << "-------------------------------------------\n";
        cout << "Type '1' to show weapon list and therefore buy a weapon;\nType '2' to show stats for every weapon;\nType '-1' to leave the shop\n";
        cout << "-------------------------------------------\n";
        cin >> numChoice;
        clearInput();
        switch (numChoice) {
        case 1:
        {
            int i = 1;
            cout << "\n-------------------------------------------\n";
            for (const auto& weapon : weapons) {
                cout << i++ << ". " << weapon.getName();
                if (!weapon.getIsBought()) {
                    cout << "; Price: " << weapon.getPrice() << "; Level required: " << weapon.getLvlReq() << "; Can buy - " << ((myPlayer->getLevel() >= weapon.getLvlReq() && myPlayer->getMoney() >= weapon.getPrice()) ? "Yes" : "No");
                }
                else {
                    cout << "; You own this weapon!";
                }
                cout << "\n";
            }
            cout << "-------------------------------------------\n";
        }
        cout << "\n-------------------------------------------\n";
        cout << "!Before buying a weapon make sure you have enough money and level!\n";
        cout << "To buy a weapon, type its number or its name: ";
        std::getline(cin >> std::ws, choice);
        cout << "-------------------------------------------\n";
        {
            bool found = false;
            int i = 1;

            for (auto& weapon : weapons) {
                string indexStr = std::to_string(i++);
                if ((toLowerString(choice) == toLowerString(weapon.getName()) || indexStr == choice)) {
                    found = true;
                    if (weapon.getIsBought()) {
                        cout << "You already own " << weapon.getName() << "!\nDo you want to equip it? 'Y' for yes, 'N' for no:\n";
                        std::getline(cin >> std::ws, choice);
                        if (toLowerString(choice) == "y") {
                            myPlayer->setCurrentWeapon(&weapon);
                            cout << "Successfully equipped " << weapon.getName() << "!\n";
                        }
                        break;
                    }
                    if (myPlayer->getMoney() >= weapon.getPrice()) {
                        if (myPlayer->getLevel() >= weapon.getLvlReq()) {
                            cout << "You have enough money to buy " << weapon.getName() << ". Type 'Y' if you want to buy it; Type 'N' if you don't want to buy it\n";
                            std::getline(cin >> std::ws, choice);
                            if (toLowerString(choice) == "y") {
                                weapon.setIsBought(true);
                                myPlayer->spendMoney(weapon.getPrice());
                                myPlayer->setCurrentWeapon(&weapon);
                                cout << "Successfully bought " << weapon.getName() << " for " << weapon.getPrice() << "$\nThis weapon is now equipped. (if you want to change equipped weapon, go to inventory from menu)\n";
                                myPlayer->addWeaponToInventory(weapon.getId());
                                break;
                            }
                            else if (toLowerString(choice) == "n") {
                                break;
                            }
                            else {
                                cout << "Error! Try again!\n\n";
                                break;
                            }
                        }
                        else {
                            cout << "Your level is not enough to buy " << weapon.getName() << "!\n";
                        }
                    }
                    else {
                        cout << "You have not enough money to buy " << weapon.getName() << "!\n";
                    }
                }
            }
            if (!found) cout << "ERROR! Weapon is not found!\n";
        }
        break;
        case 2: printWeaponCatalogue();
            break;
        case -1:
            isLeaving = true;
            break;
        default:cout << "Error! Try again\n";
            break;

        }
    }

    cout << "\n-------------------------------------------\n\n\n";
}
void GameManager::armorShop() {
    cout << "\n\n==================================================\n";
    cout << "                     ARMOR SHOP";
    cout << "\n==================================================\n\n";
    cout << "\n-------------------------------------------\n";
    bool isLeaving = false;
    char choice;
    while (!isLeaving) {
        cout << "Your current Armor class is " << myPlayer->getArmor() << "\n";
        if (myPlayer->getArmor() > 0) {
            cout << "Your armor reflects " << armorClassFormula(myPlayer->getArmor()) * 100 << "% damage\n";
        }
        if (myPlayer->getArmor() < 4) {
            cout << "To buy " << myPlayer->getArmor() + 1 << " armor class you have to spend " << myPlayer->getArmorPrice(myPlayer->getArmor() + 1) << "$ and it will reflect " << armorClassFormula(myPlayer->getArmor() + 1) * 100 << "% damage\n";
            if (myPlayer->getArmorPrice(myPlayer->getArmor() + 1) > myPlayer->getMoney()) {
                cout << "You have not enough money to buy " << myPlayer->getArmor() + 1 << " armor class!\n";
                isLeaving = true;
                continue;
            }
        }
        else {
            cout << "You own max level of armor! It deflects " << armorClassFormula(myPlayer->getArmor()) * 100 << "% damage\n";
            isLeaving = true;
            continue;
        }
        cout << "Type 'Y' if you want to buy next armor class\nType 'N' if you don't want to buy next armor class\n";
        cout << "-------------------------------------------\n";
        cin >> choice;
        clearInput();
        switch (toupper(choice)) {
        case 'Y':
            myPlayer->setArmor(myPlayer->getArmor() + 1);
            myPlayer->spendMoney(myPlayer->getArmorPrice(myPlayer->getArmor()));
            cout << "You successfully bought " << myPlayer->getArmor() << " class for " << myPlayer->getArmorPrice(myPlayer->getArmor()) << "$\n";
            break;
        case 'N':
            isLeaving = true;
            continue;
            break;
        default:
            cout << "Error! Try again\n";
            break;
        }
    }
    cout << "-------------------------------------------\n\n\n";
}
void GameManager::chooseDifficulty() {
    char choice;
    bool isChosen=false;
    cout << "\n==================================================\n";
    cout <<   "            CHOOSE A GAME DIFFICULTY";
    cout << "\n==================================================\n";
    while (!isChosen) {
        cout << "\nType '1' or 'E' to choose easy mode\n";
        cout << "Type '2' or 'N' to choose normal mode\n";
        cout << "Type '3' or 'H' to choose hard mode\n";
        cin >> choice;
        clearInput();
        switch (toupper(choice)) {
        case '1':
        case 'E':
            setDifficulty(DifficultyLevel::EASY);
            currentConfig = EASY_CONFIG;
            isChosen = true;
            break;
        case '2':
        case 'N':
            setDifficulty(DifficultyLevel::MEDIUM);
            currentConfig = MEDIUM_CONFIG;
            isChosen = true;
            break;
        case '3':
        case 'H':
            setDifficulty(DifficultyLevel::HARD);
            currentConfig = HARD_CONFIG;
            isChosen = true;
            break;
        default:
            cout << "Error! Try again!";
            break;
        }
    }
    cout << "You have succesfully chosen " << currentConfig.difficultyName << " difficulty!\n";
}

Weapon* GameManager::getWeaponById(int id) {
    for (auto& weapon : weapons) {
        if (weapon.getId() == id) {
            return &weapon;
        }
    }
    return nullptr;
}
bool GameManager::loadData(SaveManager save) {
    LoadingStats loadedData;
    loadedData = save.Load();
    if (!loadedData.isLoadingOk) {
        return false;
    }
    else {
        myPlayer = std::make_unique<Player>();

        if (getWeaponById(loadedData.currentWeaponId) == nullptr) {
            return false;
        }
        bool currentWeaponIsInInventory=false;
        for (const int id : loadedData.inventory) { // importing inventory and checking if current weapon is in inventory
            myPlayer.get()->addWeaponToInventory(id);
            if (id == loadedData.currentWeaponId)
                currentWeaponIsInInventory = true;
        }
        if (!currentWeaponIsInInventory) {
            return false;
        }
        if (loadedData.difficultyName == "easy")
            currentConfig = EASY_CONFIG;
        else if (loadedData.difficultyName == "medium")
            currentConfig = MEDIUM_CONFIG;
        else if (loadedData.difficultyName == "hard")
            currentConfig = HARD_CONFIG;
        else {
            return false;
        }
        myPlayer.get()->setCurrentWeapon(getWeaponById(loadedData.currentWeaponId)); // importing current weapon
        myPlayer.get()->setArmor(loadedData.armor);
        myPlayer.get()->setLevel(loadedData.level);
        myPlayer.get()->setMaxHp(loadedData.maxHp);
        myPlayer.get()->setHp(loadedData.hp);
        myPlayer.get()->AddXp(loadedData.playerXp);
        myPlayer.get()->setMoney(loadedData.money);
        myPlayer.get()->addKills(loadedData.kills);
        myPlayer.get()->setName(loadedData.name);
        updateEnemyCounts();
        return true;
    }
}


void GameManager::updateEnemyCounts() {
    currentConfig.easyNum = 0;
    currentConfig.medNum = 0;
    currentConfig.hardNum = 0;
    for (const auto& enemy : enemies) { // finding out number of every diffuclty type for each enemy
        if (enemy.getDifficulty() == DifficultyLevel::EASY) {
            currentConfig.easyNum++;
            currentConfig.medNum++;
            currentConfig.hardNum++;
            //cout << "EASY\n" << enemy.getName() << "\n";

        }
        else if (enemy.getDifficulty() == DifficultyLevel::MEDIUM) {
            currentConfig.medNum++;
            currentConfig.hardNum++;
            //cout << "NORMAL\n";
        }
        else if (enemy.getDifficulty() == DifficultyLevel::HARD) {
            currentConfig.hardNum++;
            //cout << "HARD\n";
        }
    }

}