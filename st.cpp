//a student places books one above another in a table a new book is alwys  placed on the top and only the top most book can be 
//write a cpp program using an array based stack insert a book id an remove te free books from the top.after removing the books

#include<iostream>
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
        char removedBookId = stack[top];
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
    push('A');
    push('B');
    push('C');
    display();
    pop();
    display();
 return 0;   
}
