//write a cpp program to implement a stack using an array .perfome the following opratoon. push element into the stack , pop an element from the stack, display the element of the stack and display the TOP element
#include <iostream>
using namespace std;
int b=10;
int stack[10];
int top=-1;
void push(int element)
{
    if(top>=b-1)
    {
        cout<<"Stack Overflow"<<endl;
    }
    else
    {
        top++;
        stack[top]=element;
        cout<<element<<" pushed into stack"<<endl;
    }
}
void pop()
{
    if(top<0)
    {
        cout<<"Stack Underflow"<<endl;
    }
    else
    {
        cout<<stack[top]<<" popped from stack"<<endl;
        top--;
    }
}
void display()
{
    if(top<0)
    {
        cout<<"Stack is empty"<<endl;
    }
    else
    {
        cout<<"Elements in stack are: ";
        for(int i=top;i>=0;i--)
        {
            cout<<stack[i]<<" ";
        }
        cout<<endl;
    }
}
void topelement()
{
    if(top<0)
    {
        cout<<"Stack is empty"<<endl;
    }
    else
    {
        cout<<"Top element is: "<<stack[top]<<endl;
    }
}
int main()
{
    push(10);
    pop();
    display();
    topelement();
return 0;
}