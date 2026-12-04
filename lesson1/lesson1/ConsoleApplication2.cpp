#include <iostream>
#include <random> // для std::random_device, std::mt19937, std::uniform_int_distribution
using namespace std;

int main()
{
    setlocale(LC_ALL, "ru-RU.utf-8");

    const int maxHeroHp = 100;
    const int swordDamage = 10;
    const int guardDamage = 11;
    const int potionHealing = 10;
    const int maxMana = 50;          
    const int spellManaCost = 15;    
    const int spellMinDamage = 5;   
    const int spellMaxDamage = 15;   

    int heroHP = maxHeroHp;
    int guardHp = 50;
    int potions = 2;
    int mana = maxMana;  
    
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<int> spellDist(spellMinDamage, spellMaxDamage);
    uniform_int_distribution<int> blockDist(0, 1); 

    string action;

    for (int strike = 1; strike <= 3; strike++)
    {
        cout << "Удар гонга " << strike << "\n";
    }

    while (heroHP != 0 && guardHp > 0)
    {
        cout << "\nГерой: " << heroHP << "\n" << "/" << maxHeroHp << " HP"
             << "| Страж: " << guardHp << " HP"
             << "| Зелья: " << potions
             << "| Мана: " << mana << "/" << maxMana << "\n";
        cout << "1 - ударить, 2 - выпить зелье, 3 - блок, 4 - магический выстрел, 0 - уйти домой\n";
        cout << "Ваш ход: ";

        cin >> action;

        bool heroBlocked = false; 

        if (action == "1")
        {
            guardHp -= swordDamage;
            cout << "Вы нанесли " << swordDamage << " урона\n";
            cout << "HP стражника: " << guardHp << "\n";
        }
        else if (action == "2")
        {
            if (potions == 0)
            {
                cout << "Зелья кончились\n";
                continue;
            }

            if (heroHP == maxHeroHp)
            {
                cout << "Достигнуто максимальное здоровье\n";
                continue;
            }

            heroHP += potionHealing;
            if (heroHP > maxHeroHp)
            {
                heroHP = maxHeroHp;
            }

            --potions;
            cout << "Вы выпили зелье, теперь у вас: " << heroHP << "/" << maxHeroHp << "\n";
        }
        else if (action == "3")
        {
            int blockRoll = blockDist(gen);
            if (blockRoll == 1)
            
            {
                heroBlocked = true;
                cout << "Вы успешно заблокировали атаку стражника!\n";
            }
            else
            {
                cout << "Вы попытались заблокировать, но не успели.\n";
            }
        }
        else if (action == "4")
        {
            if (mana < spellManaCost)
            {
                cout << "Недостаточно маны для магического выстрела\n";
                continue;
            }

            mana -= spellManaCost;
            int spellDamage = spellDist(gen);
            guardHp -= spellDamage;
            cout << "Вы применили магический выстрел и нанесли " << spellDamage << " урона\n";
            cout << "HP стражника: " << guardHp << "\n";
        }
        else
        {
            cout << "Неверная команда\n";
            continue;
        }

        if (guardHp > 0)
        {
            if (!heroBlocked)
            {
                heroHP -= guardDamage;
                if (heroHP < 0)
                {
                    heroHP = 0;
                }
                cout << "Страж ударил, осталось: " << heroHP << "/" << maxHeroHp << "\n";
            }
            else
            {
                cout << "Атака стражника заблокирована, урон не получен.\n";
            }
        }
    }

    if (guardHp <= 0)
    {
        cout << "Победа, вы прошли через охранника пятерочки";
    }
    else
    {
        cout << "Поражение, вы протрезвели и вас не пустили в магаз";
    }

    return 0;
}
