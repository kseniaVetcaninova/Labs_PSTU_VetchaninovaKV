#include <iostream>
#include <stack>
#include <string>

using namespace std;

bool checkBrackets(const string& s) 
{
    stack<char> st;

    for (char c : s) 
    {
        if (c == '(' || c == '[' || c == '{') 
        {
            st.push(c);
        }
        else if (c == ')' || c == ']' || c == '}') 
        {
            if (st.empty())
                return false;

            char open = st.top();
            st.pop();
            if ((c == ')' && open != '(') || (c == ']' && open != '[') || (c == '}' && open != '{')) 
                return false;
        }
    }
    return st.empty();
}

int main() 
{
    setlocale(LC_ALL,".65001");
    string s;
    getline(cin, s);

    if (checkBrackets(s)) 
    {
        cout << "Скобки расставлены верно" << endl;
    } 
    else 
        cout << "Скобки расставлены неверно" << endl;
    return 0;
}