#include<iostream>
using namespace std;
int stack[5];
int top=-1;
void push(int x)
{
    if(top==4)
    {
        cout<<"Stack Overflow"<<endl;
    }
    else
    {
        top++;
        stack[top]=x;
    }
}
int pop()
{
    if(top==-1)
    {
        cout<<"Stack Underflow"<<endl;
        return -1;
    }
    else
    {
        int x=stack[top];
        top--;
        return x;
    }
}
int peek()
{
    if(top==-1)
    {
        cout<<"Stack is empty"<<endl;
        return -1;
    }
    else
    {
        return stack[top];
    }
}
void display()
{
    if(top==-1)
    {
        cout<<"Stack is empty"<<endl;
    }
    else
    {
        cout<<"Stack elements are: ";
        for(int i=top;i>=0;i--)
        {
            cout<<stack[i]<<" ";
        }
        cout<<endl;
    }
}
int main()
{
    int choice,x;
    while(1)
    {
        cout<<"1.Push"<<endl;
        cout<<"2.Pop"<<endl;
        cout<<"3.Peek"<<endl;
        cout<<"4.Display"<<endl;
        cout<<"5.Exit"<<endl;
        cout<<"Enter your choice: ";
        cin>>choice;
        switch(choice)
        {
            case 1:
                cout<<"Enter the element to be pushed: ";
                cin>>x;
                push(x);
                break;
            case 2:
                x=pop();
                if(x!=-1)
                {
                    cout<<"Popped element is: "<<x<<endl;
                }
                break;
            case 3:
                x=peek();
                if(x!=-1)
                {
                    cout<<"Top element is: "<<x<<endl;
                }
                break;
            case 4:
                display();
                break;
            case 5:
                exit(0);
            default:
                cout<<"Invalid choice"<<endl;
        }
    }
    return 0;
}
