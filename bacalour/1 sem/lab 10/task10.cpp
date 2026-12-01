#include <iostream>
#include <cstdlib>
using namespace std;

int main()
{
    setlocale(LC_ALL,".65001");
    int rows, cols, delrow;
    cout << "Введите количество строк: ";
    cin >> rows;
    cout << "Введите количество столбцов: ";
    cin >> cols;
    if(rows <= 0 || cols <= 0)
    {
        cout << "Ошибка: размеры массива должны быть больше нуля." << endl;
        return 1;
    }
    int** arr = new int*[rows];
    for(int i = 0; i < rows; i++)
        arr[i] = new int[cols];
    cout << "Исходный массив:" << endl;
    for(int i = 0; i < rows; i++)
    {
        for(int j = 0; j < cols; j++)
        {
            arr[i][j] = rand()%100 + 1;
            cout << arr[i][j] << "\t";
        }
        cout << endl;
    }
    cout << "Введите номер строки для удаления (от 1 до " << rows << "): ";
    cin >> delrow;
    int delidx = delrow - 1, newrows = rows - 1, res = 0;
    int** result = new int*[newrows];
    for(int i = 0; i < rows; i++)
    {
        if(i == delidx) continue;
        result[res] = new int[cols];
        for(int j = 0; j < cols; j++)
        {
            result[res][j] = arr[i][j];
        }
        res++;
    }
    cout << "Массив после удаления строки: " << endl;
    for(int i = 0; i < newrows; i++)
    {
        for(int j = 0; j < cols; j++)
            cout << result[i][j] << "\t";
        cout << endl;
    }
    for(int i = 0; i < rows; i++)
        delete[] arr[i];
    delete[] arr;
    for(int i = 0; i < newrows; i++)
        delete[] result[i];
    delete[] result;
    return 0;

}