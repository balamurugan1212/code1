#include<iostream>
using namespace std;
struct node
{
    char data;
    node* next;
     
};
int main()
{
    node* head = NULL;
    node* second = NULL;
    node* third = NULL;
    node* fourth = NULL;
    node* fifth = NULL;

    head = new node();
    second = new node();
    third = new node();
    fourth = new node();
    fifth = new node();

    head->data = 'A'; 
    head->next = second; 
    second->data = 'B';
    second->next = third;
    third->data = 'C';
    third->next = fourth;
    fourth->data = 'D'; 
    fourth->next = fifth;
    fifth->data = 'E'; 
    fifth->next = NULL;

    node* currentNode = head;
    while (currentNode != NULL) {
        cout << currentNode->data << " ";
        currentNode = currentNode->next;
    }
    cout << endl;

    currentNode = head;
    int position = 0;
    while (currentNode != NULL) {
        position++;
        if (currentNode->data == 'C') {
            cout << "Element 'C' found at position: " << position << endl;
            break;
        }
        currentNode = currentNode->next;
    }
    node* newNode = new node();
    newNode->data = 'F';
    newNode->next = head;
    head = newNode;

    
    currentNode = head;
    cout << "Final linked list: ";
    while (currentNode != NULL) {
        cout << currentNode->data << " ";
        currentNode = currentNode->next;
    }
    cout << endl;
    

    return 0;
}

