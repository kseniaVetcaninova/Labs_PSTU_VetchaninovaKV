#include <iostream>
#include <fstream>
#include <string>
#include <windows.h> 
using namespace std;


void createFile(const string& filename) 
{
    ofstream fout(filename);
    if (!fout.is_open()) 
    {
        cout << "Ошибка создания файла " << filename << endl;
        return;
    }
    fout << "1. Программирование развивает логическое мышление." << endl;
    fout << "2. Текстовые файлы хранят информацию в виде символов. " << endl;
    fout << "3. Язык C++ предоставляет мощные средства работы с потоками. " << endl;
    fout << "4. Алгоритмы и структуры данных — основа разработки." << endl;
    fout << "5. Каждая строка в файле заканчивается символом переноса. "<< endl;
    fout << "6. Работа с памятью требует внимательности от программиста. " << endl;
    fout << "7. Функции позволяют структурировать исходный код. " << endl;
    fout << "8. Отладка помогает находить и исправлять ошибки. "<< endl;
    fout << "9. Чтение и запись выполняются последовательно. " << endl;
    fout << "10. Компьютерные науки стремительно развиваются. " << endl;
    fout << "11. Успешное выполнение лабораторной работы. " << endl;

    fout.close();
}

void printFile(const string& filename) 
{
    ifstream fin(filename);
    if (!fin.is_open()) 
    {
        cout << "Ошибка открытия файла " << filename << endl;
        return;
    }

    cout << " Содержимое файла " << filename << endl;
    string line;
    while (getline(fin, line)) 
    {
        cout << line << endl;
    }
    fin.close();
}

void copyLines(const string& sourceFile, const string& destFile, int N, int K) 
{
    ifstream fin(sourceFile);
    ofstream fout(destFile);
    if (!fin.is_open() || !fout.is_open()) 
    {
        cout << "Ошибка открытия файлов для копирования!" << endl;
        return;
    }

    string line;
    int currentLine = 1;

    while (getline(fin, line)) 
    {
        if (currentLine >= N && currentLine <= K) 
        {
            fout << line << "\n";
        }
        currentLine++;
    }

    fin.close();
    fout.close();
}

int countConsonants(const string& filename) 
{
    ifstream fin(filename);
    if (!fin.is_open()) 
    {
        cout << "Ошибка открытия файла " << filename << endl;
        return -1;
    }

    const string consonants = "бвгджзйклмнпрстфхцчшщБВГДЖЗЙКЛМНПРСТФХЦЧШЩ"
                              "bcdfghjklmnpqrstvwxyzBCDFGHJKLMNPQRSTVWXYZ";

    int count = 0;
    string line;
    while (getline(fin, line)) 
    {
        for (char ch : line) 
        {
            if (consonants.find(ch) != string::npos) {
                count++;
            }
        }
    }

    fin.close();
    return count;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    const string file1 = "F1.txt";
    const string file2 = "F2.txt";
    createFile(file1);
    printFile(file1);
    int N, K;
    cout << "Введите начальный номер строки (N): ";
    cin >> N;
    cout << "Введите конечный номер строки (K): ";
    cin >> K;
    cout << endl;

    if (N < 1 || K < N) 
    {
        cout << "Некорректный диапазон строк!" << endl;
        return 1;
    }
    copyLines(file1, file2, N, K);
    printFile(file2);
    int result = countConsonants(file2);
    cout << "Количество согласных букв в файле " << file2 << ": " << result << endl;

    return 0;
}
