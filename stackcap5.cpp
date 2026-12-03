//write cpp program to implement a stack using of integer  with a maximum capacity of 5. handle both stack overflow and stack underflow conditions. implement the following functions: push(), pop(), display()
#include <iostream>
using namespace std;
int stack[5];
int top = -1;
void push(int value)
{
    if (top >= 4)
    {
        cout << "Stack Overflow" << endl;
    }
    else
    {
        top++;
        stack[top] = value;
        cout << "Pushed " << value << " to stack" << endl;
    }
}
void pop()
{
    if (top <= 0)
    {
        cout << "Stack Underflow" << endl;
    }
    else
    {
        cout << "Popped " << stack[top] << " from stack" << endl;
        top--;
    }
}
void display()
{
    if (top < 0)
    {
        cout << "Stack is empty" << endl;
    }
    else
    {
        cout << "Stack elements are: ";
        for (int i = top; i >= 0; i--)
        {
            cout << stack[i] << " ";
        }
        cout << endl;
    }
}
int main()
{
    push(16);
    pop();
    display();
return 0;    
}