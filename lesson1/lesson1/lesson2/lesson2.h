#include <iostream>

using namespace std;

int calculateDamage(int baseDamage, bool targetIsBlocked)
{
    if (targetIsBlocked)
    {
        return baseDamage / 2;
    }
    return baseDamage;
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
    cout << "Совершено хоров: " << turns << "\n";

    if (guardHp <= 0)
    {
        cout << "\nПобеда, ворота открыты\nВаше здоровье: " << heroHp << " HP\n";
    }
    else
    {
        cout << "\nТы проиграл эту битву\n";
    }
}

int main()
{
    cout << calculateDamage(11, false) << endl;
    int test = calculateDamage(20, true);

    return 0;
}
