#include <iostream>
#include <clocale>
using namespace std;

int towers[3][5] = {0};
int step = 0;

void show()
{
    cout << "Ход " << step << endl;
    for(int i = 4; i >= 0; i--)
    {
        for(int j = 0; j < 3; j++)
        {
            if (towers[j][i] == 0)
                cout << "_|_";
            else
                cout << "_" << towers[j][i] << "_";
            cout << " ";

        }
        cout << endl;
    }
    cout << endl;
    cout << " |  ||  |||\n" << endl;
}
void move(int from, int to)
{
    int disk = 0;
    for(int i = 4; i >=0; i--)
    {
        if(towers[from][i] != 0)
        {
            disk = towers[from][i];
            towers[from][i] = 0;
            break;
        }
    }
    for(int i = 0; i < 5; i++)
    {
        if(towers[to][i] == 0)
        {
            towers[to][i] = disk;
            break;
        }
    }
    step++;
    show();
}
void hanoi(int n, int from, int to, int temp)
{
    if(n == 1)
    {
        move(from, to);
        return;
    }
    hanoi(n - 1, from, temp, to);
    move(from,to);
    hanoi(n - 1, temp, to, from);
}

int main()
{
    setlocale(LC_ALL, ".65001");
    towers[0][0] = 5;
    towers[0][1] = 4;
    towers[0][2] = 3;
    towers[0][3] = 2;
    towers[0][4] = 1;
    show();
    hanoi(5,0,2,1);

    return 0;
}