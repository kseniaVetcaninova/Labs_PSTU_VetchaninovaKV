#include <iostream>
using namespace std;

int main()
{
    int n, m;
    setlocale(LC_ALL,".65001");
    cout << "Введите количество строк и столбцов: ";
    cin >> n >> m;
    int** mat = new int*[n];
    for(int i = 0; i < n; ++i)
        mat[i] = new int[m];
    for( int i =0; i < n; ++i)
    {
        for(int j = 0; j < m; ++j)
        {
            if(n == 1 || m == 1)
                mat[i][j] = 1;
            else if (i >= j || i + j >= n - 1)
                mat[i][j] = 1;
            else 
                mat[i][j] = 0;

        }
    }
    for(int i = 0; i < n; ++i)
    {
        for(int j = 0; j < m; ++j)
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