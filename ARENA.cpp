#include <Windows.h>
#pragma execution_character_set("utf-8")
#include <iostream>
#include <string>
#include <memory>
#include <fstream>
#include "json.hpp"   // скаченая библ.

using namespace std;
using json = nlohmann::json; // использовать сокращенное название.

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

    string getName() { return name; }
    int getHP() { return hp; }
    int getDamage() { return damage; }

    void setHP(int h) { hp = h; }
    void setDamage(int d) { damage = d; }

    void takeDamage(int d) {
        hp -= d;
        if (hp < 0) hp = 0;
    }

    virtual int attack() {
        return damage;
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

unique_ptr<Hero> createHero(int choice) {
    if (choice == 1) return make_unique<Warrior>();
    if (choice == 2) return make_unique<Archer>();
    if (choice == 3) return make_unique<Mage>();

    return nullptr;
}

unique_ptr<Hero> createHero(string name) {
    if (name == "Воин") return make_unique<Warrior>();
    if (name == "Лучник") return make_unique<Archer>();
    if (name == "Маг") return make_unique<Mage>();

    return nullptr;
}

int inputNumber(string message, int min, int max) {
    int number;

    while (true) {
        try {
            cout << message;

            string input;
            getline(cin, input);
            number = stoi(input);

            if (number >= min && number <= max)
                return number;

            cout << "Введите число от " << min << " до " << max << endl;
        }
        catch (...) {
            cout << "Ошибка ввода!\n";
        }
    }
}

// Сохранение игры
void saveGame(Hero& player, Hero& enemy) {
    json data;  // создание json-объекта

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

    ofstream file("save.json");   //класс для записи информации в файл
    file << data;
    file.close(); //дескриптор файла, который ОС выдала при открытии

    cout << "Игра сохранена!\n";
}

// Загрузка игры
bool loadGame(unique_ptr<Hero>& player, unique_ptr<Hero>& enemy) {
    try {
        ifstream file("save.json");   // каласс для чтения информации в файле

        if (!file.is_open())    // проверка файла (из методички)
        {
            cout << "Сохранение не найдено!\n";
            return false;
        }

        json data;
        file >> data;

        player = createHero(data["player"]["name"].get<string>());
        enemy = createHero(data["enemy"]["name"].get<string>());

        if (!player || !enemy)
            return false;

        player->setHP(data["player"]["hp"]);
        player->setDamage(data["player"]["damage"]);

        enemy->setHP(data["enemy"]["hp"]);
        enemy->setDamage(data["enemy"]["damage"]);

        cout << "Игра загружена!\n";
        return true;
    }
    catch (...) {
        cout << "Ошибка загрузки!\n";
        return false;
    }
}

void battle(Hero& player, Hero& enemy) {
    cout << "\n" << player.getName()
        << " против " << enemy.getName() << "!\n";

    while (player.getHP() > 0 && enemy.getHP() > 0) {
        cout << "\nВаше HP: " << player.getHP();
        cout << "\nHP противника: " << enemy.getHP();

        cout << "\n\n1. Атака";
        cout << "\n2. Защита";
        cout << "\n3. Сохранить игру";
        cout << "\n0. В главное меню\n";

        int choice = inputNumber("Выбор: ", 0, 3);

        if (choice == 0) return;

        if (choice == 3) {
            saveGame(player, enemy);
            continue;
        }

        int damage = enemy.attack();

        if (choice == 1) {
            enemy.takeDamage(player.attack());
            cout << "Вы атаковали!\n";
        }
        else {
            damage = damage / 2;
            cout << "Вы защищаетесь!\n";
        }

        if (enemy.getHP() == 0) {
            cout << "Вы победили!\n";
            break;
        }

        player.takeDamage(damage);
        cout << "Противник атаковал! Вы получили "
            << damage << " урона.\n";
    }

    if (player.getHP() == 0)
        cout << "Вы проиграли!\n";
}

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    while (true) {
        cout << "\n===== АРЕНА ГЕРОЕВ =====\n";
        cout << "1. Новая игра\n";
        cout << "2. Загрузить игру\n";
        cout << "0. Выход\n";

        int choice = inputNumber("Выбор: ", 0, 2);

        if (choice == 0) break;

        unique_ptr<Hero> player;
        unique_ptr<Hero> enemy;

        if (choice == 1) {
            cout << "\n1. Воин\n2. Лучник\n3. Маг\n";

            int hero = inputNumber("Ваш герой: ", 1, 3);
            player = createHero(hero);

            cout << "\n1. Воин\n2. Лучник\n3. Маг\n";

            int opponent = inputNumber("Ваш соперник: ", 1, 3);
            enemy = createHero(opponent);
        }

        if (choice == 2) {
            if (!loadGame(player, enemy))
                continue;
        }

        battle(*player, *enemy);
    }

    return 0;
}
