#include <iostream>
#include <string>
#include <clocale>

using namespace std;

int main()
{
    string s = "123 abc";
    s.insert(100, "defghklmno");
    cout << s;

}