#include <iostream>
#include <string>
#include <clocale>

using namespace std;

int main()
{
    setlocale(LC_ALL, ".65001");
    string s;
    cin >> s;
    if(s.size() > 5)
    {
        s[0] = 'X';
    }
    s[-1] = 'X';
    for ( int i = s.size() - 1; i >= 0; i--)
        cout << s[i];
    return 0;
}