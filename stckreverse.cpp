//write cpp program to reverse the string using stack.
#include <iostream>
#include <stack>
#include <string>
using namespace std;

int main()
{
    stack<char> s;
    string str = "Hello, World!";
    cout << "Original string: " << str << endl;

   
    for (char c : str)
    {
        s.push(c);
    }

    
    string reversed = "";
    while (!s.empty())
    {
        reversed += s.top();
        s.pop();
    }

    cout << "Reversed string: " << reversed << endl;
    return 0;
}