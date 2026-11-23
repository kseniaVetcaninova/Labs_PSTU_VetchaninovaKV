#include <iostream>
#include <clocale>
using namespace std;

int board[8][8] = {0};
int step = 0;
void show()
{
    cout << "  _A_ _B_ _C_ _D_ _E_ _F_ _G_ _H_ " << endl;
    for(int row = 0; row < 8; row++)
    {
        cout << "_" << (8 - row) << "_";
        for(int col = 0; col < 8; col++)
        {
            if(board[row][col] == 1)
                cout << "[Q] ";
            else
                cout << "[_] ";
        }
        cout << endl;
    }
    cout << endl;
}
bool safe(int row, int col)
{
    for(int i = row + 1; i < 8; i++ )
        if(board[i][col] == 1) return false;
    for(int i = row + 1, j = col + 1; i < 8 && j < 8; i++, j++ )
        if(board[i][j] == 1) return false;
    for(int i = row + 1, j = col - 1; i < 8 && j >= 0; i++, j-- )
        if(board[i][j] == 1) return false;
    return true;
}
bool SQ(int row)
{
    if(row < 0) return true;
    for(int col = 7; col >=0; col--)
    {
        if(safe(row, col))
        {
            board[row][col] = 1;
            step++;
    
            cout << "Промежуточный шаг №" << step << endl;
            show();
            if(SQ(row - 1)) return true;
            board[row][col] = 0;
            show();
        }
    }
    return false;
}

int main()
{
    setlocale(LC_ALL, ".65001");
    if(SQ(7))
        show();
    else
        cout << "Решений нет" << endl;
    
    return 0;
}