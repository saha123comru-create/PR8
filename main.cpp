#include <iostream>
#include <list>
#include <map>
#include <algorithm>
#include <iterator>
#include <random>
#include <string>
#include <limits>
#include <windows.h>

// Базовий клас та похідні класи з ідентифікатором ID
class Transport {
protected:
    int id;
    std::string model;

public:
    Transport(int id, std::string model) : id(id), model(std::move(model)) {}
    virtual ~Transport() = default;

    int getId() const { return id; }
    virtual void print() const {
        std::cout << "ID: " << id << ", Модель: " << model;
    }
};

class Car : public Transport {
    int doors;

public:
    Car(int id, std::string model, int doors)
        : Transport(id, std::move(model)), doors(doors) {}

    void print() const override {
        Transport::print();
        std::cout << ", Тип: Авто, Дверей: " << doors << '\n';
    }
};

class Bike : public Transport {
    bool hasBasket;

public:
    Bike(int id, std::string model, bool hasBasket)
        : Transport(id, std::move(model)), hasBasket(hasBasket) {}

    void print() const override {
        Transport::print();
        std::cout << ", Тип: Велосипед, Кошик: " << (hasBasket ? "так" : "ні") << '\n';
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    // --- Завдання 2–4: Два std::list, сортування, std::merge та вивід ---
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> oddDist(1, 49);
    std::uniform_int_distribution<int> evenDist(1, 50);

    // 10 непарних непослідовних чисел
    std::list<int> oddList;
    for (int i = 0; i < 10; ++i) {
        oddList.push_back(oddDist(gen) * 2 - 1);
    }

    // 10 парних непослідовних чисел через ітератор та генератор випадкових чисел
    std::list<int> evenList;
    std::back_insert_iterator<std::list<int>> it(evenList);
    for (int i = 0; i < 10; ++i) {
        *it = evenDist(gen) * 2;
        ++it;
    }

    // Сортування та об'єднання у третій список через std::merge()
    oddList.sort();
    evenList.sort();

    std::list<int> mergedList;
    std::merge(
        oddList.begin(), oddList.end(),
        evenList.begin(), evenList.end(),
        std::back_inserter(mergedList)
    );

    // Вивід трьох списків на екран
    std::cout << "Перший список (непарні): ";
    for (int x : oddList) {
        std::cout << x << ' ';
    }
    std::cout << '\n';

    std::cout << "Другий список (парні): ";
    for (int x : evenList) {
        std::cout << x << ' ';
    }
    std::cout << '\n';

    std::cout << "Третій список (об'єднаний): ";
    for (int x : mergedList) {
        std::cout << x << ' ';
    }
    std::cout << '\n';

    // --- Завдання 5–8: std::map (ключ — ID, значення — вказівник на базовий клас) та меню ---
    std::map<int, Transport*> transportMap;

    int choice = -1;
    do {
        std::cout << "\n--- Інтерактивне меню ---\n";
        std::cout << "1. Додати об'єкт похідного класу в std::map\n";
        std::cout << "2. Вивести об'єкт із std::map за ID\n";
        std::cout << "0. Вихід\n";
        std::cout << "Оберіть пункт: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Некоректний ввід.\n";
            continue;
        }

        if (choice == 1) {
            int type = 0;
            int id = 0;
            std::string model;

            std::cout << "Тип об'єкта (1 - Авто, 2 - Велосипед): ";
            std::cin >> type;

            std::cout << "Введіть ID (ціле число): ";
            std::cin >> id;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            std::cout << "Введіть модель: ";
            std::getline(std::cin, model);

            if (transportMap.find(id) != transportMap.end()) {
                delete transportMap[id];
            }

            if (type == 1) {
                int doors = 4;
                std::cout << "Кількість дверей: ";
                std::cin >> doors;
                transportMap[id] = new Car(id, model, doors);
                std::cout << "Авто додано з ID = " << id << '\n';
            } else if (type == 2) {
                int basketChoice = 0;
                std::cout << "Є кошик? (1 - так, 0 - ні): ";
                std::cin >> basketChoice;
                transportMap[id] = new Bike(id, model, basketChoice != 0);
                std::cout << "Велосипед додано з ID = " << id << '\n';
            } else {
                std::cout << "Невідомий тип об'єкта.\n";
            }
        } else if (choice == 2) {
            if (transportMap.empty()) {
                std::cout << "Контейнер std::map порожній.\n";
                continue;
            }

            int searchId = 0;
            std::cout << "Введіть ID для пошуку: ";
            std::cin >> searchId;

            auto found = transportMap.find(searchId);
            if (found != transportMap.end() && found->second != nullptr) {
                found->second->print();
            } else {
                std::cout << "Об'єкт з ID " << searchId << " не знайдено.\n";
            }
        } else if (choice == 0) {
            std::cout << "Вихід із програми.\n";
        } else {
            std::cout << "Невірний пункт меню.\n";
        }
    } while (choice != 0);

    for (auto& pair : transportMap) {
        delete pair.second;
    }
    transportMap.clear();

    return 0;
}
