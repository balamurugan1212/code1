include<iostream>
using namespace std;
char stack[4];
int top = -1;
void push(char bookId) {
    if (top >= 3) {
        cout << "Stack Overflow!" << endl;
    } else {
        top++;
        stack[top] = bookId;
        cout << "Book with ID " << bookId << endl;
    }
}
int pop(){
    if (top <0)
    {
        cout << "Stack Underflow!" << endl;
        return -1; 
    } else {
        int removedBookId = stack[top];
        top--;
        cout << "Book with ID " << removedBookId << endl;
        return removedBookId;
    }
}
void display()
{
    if (top < 0) {
        cout << "Stack is empty" << endl;
    } else {
        cout << "Books in stack:";
        for (int i = top; i >= 0; i--) {
            cout << stack[i] <<" ";
        }
        cout << endl;
    }
}
int main(){
    push(101);
    push(102);
    push(103);
    display();
    pop();
    display();
 return 0;   
}