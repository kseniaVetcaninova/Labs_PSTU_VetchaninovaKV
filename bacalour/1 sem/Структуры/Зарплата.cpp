#include <iostream>
#include <string>
using namespace std;
struct Employee 
{
    string fullName;   
    int workedDays;    
    double dailyRate;  
    double bonus;      
};

int main() 
{
    setlocale(LC_ALL, ".65001");
    Employee emp;
    cout << "Введите ФИО работника: ";
    getline(cin, emp.fullName); 
    cout << "Введите количество отработанных дней: ";
    cin >> emp.workedDays;
    cout << "Введите оплату за один день: ";
    cin >> emp.dailyRate;
    cout << "Введите размер премии: ";
    cin >> emp.bonus;
    double totalSalary = (emp.workedDays * emp.dailyRate) + emp.bonus;
    cout << " Расчетный лист" << endl;
    cout << "Работник: " << emp.fullName << endl;
    cout << "Итоговая заработная плата: " << totalSalary << endl;
    return 0;
}
