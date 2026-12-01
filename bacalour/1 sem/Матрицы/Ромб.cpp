#include <iostream>
using namespace std;

int main()
{
    int n;
    setlocale(LC_ALL,".65001");
    cout << "Введите размер(нечётный) квадратной матрицы: ";
    cin >> n;
        
    int** mat = new int*[n];
    for(int i = 0; i < n; ++i)
        mat[i] = new int[n];
    int c = n/2;
    for(int i = 0; i < n; ++i)
    {
        for(int j = 0; j < n; ++j)
        {
            if(i + j == c || i + j == 3*c || i - j == c || j - i == c)
                mat[i][j] = 1;
            else
                mat[i][j] = 0;
        }
    }
    

    for(int i = 0; i < n; ++i)
    {
        for(int j = 0; j < n; ++j)
            cout << mat[i][j] << " ";
        cout << endl;
    }
    for(int i = 0; i < n; ++i)
    {
        delete[] mat[i];
    }
    delete[] mat;
    return 0;
}