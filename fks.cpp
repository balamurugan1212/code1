// write a program in cpp to implement stack data structure using linked list
#include<iostream>
using namespace std;

struct Node {
    int data;
    Node* next;
};

class Stack {
private:
    Node* top;
public:
    Stack() : top(nullptr) {}
    
    void push(int value) {
        Node* newNode = new Node{value, top};
        top = newNode;
    }
    
    void pop() {
        if (top == nullptr) {
            cout << "Stack is empty" << endl;
            return;
        }
        Node* temp = top;
        top = top->next;
        delete temp;
    }
    
    int peek() {
        if (top == nullptr) {
            cout << "Stack is empty" << endl;
            return -1;
        }
        return top->data;
    }
    
    bool isEmpty() {
        return top == nullptr;
    }
};
int main()
{
    Stack s;
    s.push(10);
    s.pop();
    cout << s.peek() << endl;
    return 0;
}