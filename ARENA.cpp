
#include <Windows.h>
#pragma execution_character_set("utf-8")
#include <iostream>
#include <string>
#include <memory>
#include <fstream>
#include <iomanip>
#include "json.hpp"

using namespace std;
using json = nlohmann::json;

class Hero {
private:
    string name;
    int hp;
    int damage;

public:
    Hero(string n, int h, int d) {
        name = n;
        hp = h;
        damage = d;
    }

    string getName() {
        return name;
    }

    int getHP() {
        return hp;
    }

    int getDamage() {
        return damage;
    }

    void setHP(int h) {
        if (h >= 0) {
            hp = h;
        }
    }

    void setDamage(int d) {
        if (d >= 0) {
            damage = d;
        }
    }

    void takeDamage(int d) {
        hp -= d;

        if (hp < 0) {
            hp = 0;
        }
    }

    virtual int attack() {
        return damage;
    }

    virtual void show() {
        cout << name << " | HP: " << hp
            << " | Урон: " << damage << endl;
    }

    virtual ~Hero() {}
};


class Warrior : public Hero {
public:
    Warrior() : Hero("Воин", 120, 20) {}
};


class Archer : public Hero {
public:
    Archer() : Hero("Лучник", 100, 25) {}
};


class Mage : public Hero {
public:
    Mage() : Hero("Маг", 80, 30) {}
};


// Создание персонажа
unique_ptr<Hero> createHero(int choice) {
    if (choice == 1)
        return make_unique<Warrior>();

    if (choice == 2)
        return make_unique<Archer>();

    if (choice == 3)
        return make_unique<Mage>();

    return nullptr;
}


// Создание персонажа по имени из сохранения
unique_ptr<Hero> createHeroByName(string name) {
    if (name == "Воин")
        return make_unique<Warrior>();

    if (name == "Лучник")
        return make_unique<Archer>();

    if (name == "Маг")
        return make_unique<Mage>();

    return nullptr;
}


// Ввод числа
int inputNumber(string message, int min, int max) {
    int number;

    while (true) {
        try {
            cout << message;

            string input;
            getline(cin, input);

            number = stoi(input);

            if (number < min || number > max) {
                cout << "Введите число от " << min
                    << " до " << max << "!\n";
            }
            else {
                return number;
            }
        }
        catch (...) {
            cout << "Ошибка ввода! Введите число.\n";
        }
    }
}


// Сохранение игры
void saveGame(Hero& player, Hero& enemy) {
    json data;

    data["player"] = {
        {"name", player.getName()},
        {"hp", player.getHP()},
        {"damage", player.getDamage()}
    };

    data["enemy"] = {
        {"name", enemy.getName()},
        {"hp", enemy.getHP()},
        {"damage", enemy.getDamage()}
    };

    ofstream file("save.json");

    if (!file.is_open()) {
        cout << "Ошибка создания файла сохранения!\n";
        return;
    }

    file << setw(4) << data;

    file.close();

    cout << "\nИгра успешно сохранена!\n";
}


// Загрузка игры
bool loadGame(unique_ptr<Hero>& player,
    unique_ptr<Hero>& enemy) {

    try {
        ifstream file("save.json");

        if (!file.is_open()) {
            cout << "\nФайл сохранения не найден!\n";
            return false;
        }

        json data;
        file >> data;
        file.close();

        string playerName =
            data.at("player").at("name").get<string>();

        string enemyName =
            data.at("enemy").at("name").get<string>();

        int playerHP =
            data.at("player").at("hp").get<int>();

        int playerDamage =
            data.at("player").at("damage").get<int>();

        int enemyHP =
            data.at("enemy").at("hp").get<int>();

        int enemyDamage =
            data.at("enemy").at("damage").get<int>();

        if (playerHP < 0 || playerHP > 120 ||
            enemyHP < 0 || enemyHP > 120 ||
            playerDamage < 0 || enemyDamage < 0) {
            cout << "\nОшибка данных сохранения!\n";
            return false;
        }

        unique_ptr<Hero> newPlayer =
            createHeroByName(playerName);

        unique_ptr<Hero> newEnemy =
            createHeroByName(enemyName);

        if (!newPlayer || !newEnemy) {
            cout << "\nНеизвестный персонаж в сохранении!\n";
            return false;
        }

        newPlayer->setHP(playerHP);
        newPlayer->setDamage(playerDamage);

        newEnemy->setHP(enemyHP);
        newEnemy->setDamage(enemyDamage);

        player = move(newPlayer);
        enemy = move(newEnemy);

        cout << "\nИгра успешно загружена!\n";

        return true;
    }
    catch (...) {
        cout << "\nОшибка чтения файла сохранения!\n";
        return false;
    }
}


// Выбор персонажа
void showHeroes() {
    cout << "\n--- ВЫБОР ГЕРОЯ ---\n";
    cout << "1. Воин\n";
    cout << "2. Лучник\n";
    cout << "3. Маг\n";
}


// Бой
void battle(Hero& player, Hero& enemy) {

    cout << "\nБитва начинается!\n";

    cout << player.getName() << " против "
        << enemy.getName() << "!\n";

    while (player.getHP() > 0 && enemy.getHP() > 0) {

        cout << "\n-------------------------\n";

        cout << player.getName() << " HP: "
            << player.getHP() << endl;

        cout << enemy.getName() << " HP: "
            << enemy.getHP() << endl;

        cout << "\n1. Атака\n";
        cout << "2. Защита\n";
        cout << "3. Сохранить игру\n";
        cout << "0. Выйти в главное меню\n";

        int choice = inputNumber("Ваше действие: ", 0, 3);

        // Выход из боя
        if (choice == 0) {
            cout << "\nВозвращение в главное меню.\n";
            return;
        }

        // Сохранение игры
        if (choice == 3) {
            saveGame(player, enemy);
            continue;
        }

        int enemyDamage = enemy.attack();

        if (choice == 1) {

            int playerDamage = player.attack();

            enemy.takeDamage(playerDamage);

            cout << "\nВы атаковали!\n";

            cout << "Нанесено " << playerDamage
                << " урона.\n";
        }
        else {

            enemyDamage = enemyDamage / 2;

            cout << "\nВы приняли защитную стойку!\n";
        }

        if (enemy.getHP() <= 0) {

            cout << "\nВы победили "
                << enemy.getName() << "!\n";

            cout << "ПОБЕДА!\n";

            break;
        }

        player.takeDamage(enemyDamage);

        cout << enemy.getName() << " атакует!\n";

        cout << "Вы получили " << enemyDamage
            << " урона.\n";

        if (player.getHP() <= 0) {

            cout << "\nВаш персонаж проиграл!\n";

            cout << "ПОРАЖЕНИЕ!\n";

            cout << "Игра окончена.\n";
        }
    }
}


int main() {

    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    bool game = true;

    while (game) {

        cout << "\n===== АРЕНА ГЕРОЕВ =====\n";

        cout << "1. Новая игра\n";
        cout << "2. Загрузить игру\n";
        cout << "0. Выход\n";

        int menu = inputNumber("Выбор: ", 0, 2);

        if (menu == 0) {

            cout << "Выход из игры.\n";

            break;
        }

        unique_ptr<Hero> player;
        unique_ptr<Hero> enemy;

        // Новая игра
        if (menu == 1) {

            showHeroes();

            int heroChoice =
                inputNumber("Ваш герой: ", 1, 3);

            player = createHero(heroChoice);

            cout << "\nВы выбрали: "
                << player->getName() << endl;

            cout << "\n--- ВЫБОР СОПЕРНИКА ---\n";

            cout << "1. Воин\n";
            cout << "2. Лучник\n";
            cout << "3. Маг\n";

            int enemyChoice =
                inputNumber("Ваш соперник: ", 1, 3);

            enemy = createHero(enemyChoice);

            cout << "\nВаш соперник: "
                << enemy->getName() << endl;
        }

        // Загрузка сохранения
        if (menu == 2) {

            if (!loadGame(player, enemy)) {
                continue;
            }

            cout << "\nВаш персонаж: "
                << player->getName()
                << " | HP: " << player->getHP() << endl;

            cout << "Соперник: "
                << enemy->getName()
                << " | HP: " << enemy->getHP() << endl;
        }

        // Начало или продолжение боя
        battle(*player, *enemy);
    }

    return 0;
}
