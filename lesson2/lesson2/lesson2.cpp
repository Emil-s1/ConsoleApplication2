#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

int Random(int min, int max)
{
    setlocale(LC_ALL, "ru-RU.utf-8");
    return min + rand() % (max - min + 1);
}

string PlayerChoice(int choice)
{
    if (choice == 1) return "Атака";
    if (choice == 2) return "Блок";
    if (choice == 3) return "Уклонение";
    if (choice == 4) return "Использование зелья";
    if (choice == 5) return "Побег";
    return "Неизвестное действие";
}

int calculateDamage(int baseDamage, bool targetIsBlocked, int armor)
{
    int damage = baseDamage;
    if (armor < 0) armor = 0;
    damage = damage - armor;
    if (damage < 0) damage = 0;
    if (targetIsBlocked)
    {
        return damage / 2;
    }
    return damage;
}

int HealthAfterHit(int currentHp, int damage)
{
    int remainingHp = currentHp - damage;
    if (remainingHp < 0)
    {
        return 0;
    }
    return remainingHp;
}

void PrintCombatResult(int guardHp, int heroHp, int turns)
{
    cout << "Совершено ходов: " << turns << "\n";
    if (guardHp <= 0)
    {
        cout << "\nПобеда, ворота открыты\nВаше здоровье: " << heroHp << " HP\n";
    }
    else
    {
        cout << "\nТы проиграл эту битву\n";
    }
}

bool CheckMana(int currentMana, int spellCost)
{
    return currentMana >= spellCost;
}

int main()
{
    srand(time(0));

    int baseDamage, armor;
    bool isBlocked;
    int blockInput;

    cout << "Введите базовый урон: ";
    cin >> baseDamage;

    cout << "Введите броню цели: ";
    cin >> armor;

    cout << "Цель заблокирована? (1 - да, 0 - нет): ";
    cin >> blockInput;
    isBlocked = (blockInput == 1);

    cout << "Урон: " << calculateDamage(baseDamage, isBlocked, armor) << endl;

    int currentHp, damage;
    cout << "\nВведите текущее HP: ";
    cin >> currentHp;
    cout << "Введите урон: ";
    cin >> damage;
    cout << "HP после удара: " << HealthAfterHit(currentHp, damage) << endl;

    int minR, maxR;
    cout << "\nВведите минимум для случайного числа: ";
    cin >> minR;
    cout << "Введите максимум для случайного числа: ";
    cin >> maxR;
    cout << "Случайное число: " << Random(minR, maxR) << endl;

    int choice;
    cout << "\nВведите действие (1-5): ";
    cin >> choice;
    cout << "Действие: " << PlayerChoice(choice) << endl;

    int currentMana, spellCost;
    cout << "\nВведите текущую ману: ";
    cin >> currentMana;
    cout << "Введите стоимость заклинания: ";
    cin >> spellCost;
    cout << "Маны хватает: " << (CheckMana(currentMana, spellCost) ? "да" : "нет") << endl;

    int guardHp, heroHp, turns;
    cout << "\nВведите HP стража: ";
    cin >> guardHp;
    cout << "Введите ваше HP: ";
    cin >> heroHp;
    cout << "Введите количество ходов: ";
    cin >> turns;
    PrintCombatResult(guardHp, heroHp, turns);

    return 0;
}