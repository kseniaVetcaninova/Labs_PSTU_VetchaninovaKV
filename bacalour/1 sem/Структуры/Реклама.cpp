#include <iostream>
using namespace std;
struct Advertising 
{
    int views;          
    double clickRate;   
    double avgEarnings; 
};

int main() 
{
    setlocale(LC_ALL, ".65001");
    Advertising ad;
    cout << "Введите количество показанных объявлений: ";
    cin >> ad.views;
    cout << "Введите процент посетителей, нажавших на объявление (%): ";
    cin >> ad.clickRate;
    cout << "Введите средний заработок за одно нажатие: ";
    cin >> ad.avgEarnings;
    double totalIncome = ad.views * (ad.clickRate / 100.0) * ad.avgEarnings;

    cout << " Результаты " << endl;
    cout << "Показов: " << ad.views << endl;
    cout << "Процент кликов: " << ad.clickRate << "%" << endl;
    cout << "Средний доход за клик: " << ad.avgEarnings << endl;
    cout << "Общий доход от рекламы: " << totalIncome << endl;
    return 0;
}
