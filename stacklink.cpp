#include <iostream>
using namespace std;
struct Node
{
    int data;
    Node *next;


};
Node *top =NULL;
void push(int x)
{
    Node *newNode= new Node;
    newNode->data=x;
    newNode->next=top;
    top = newNode;
    cout<<"Pushed "<<x<<" to stack"<<endl;

}
void pop()
{
    if(top==NULL)
    {
        cout<<"Stack Underflow"<<endl;
        return;
    }
    else
    {   
    Node *temp=top;
    top=top->next;
    cout<<"Popped "<<temp->data<<" from stack"<<endl;
    delete temp;

  }
}
void display()
{
    if(top==NULL)
    {
        cout<<"Stack is empty"<<endl;
        return;
    }
    else
    {
        Node *temp=top;
        cout<<"Stack elements are: ";
        while(temp!=NULL)
        {
            cout<<temp->data<<" ";
            temp=temp->next;
        }
        cout<<endl;
    }
}
int main()
{
    push(10);
    push(20);
    push(30);
    push(40);
    push(50);
    display();
    pop();
    pop();
    display();
return 0;
}