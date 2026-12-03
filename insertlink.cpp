// insertion in linklist
#include <iostream>
using namespace std;
seruct Node {
    int data;
    Node* next;
};  
int main() {
    Node* head = NULL;
    Node* second = NULL;
    Node* third = NULL;

    head = new Node();
    second = new Node();
    third = new Node();

    head->data = 1;
    head->next = second;

    second->data = 2;
    second->next = third;

    third->data = 3;
    third->next = NULL;

    // Inserting a new node at the beginning
    Node* newNode = new Node();
    newNode->data = 0;
    newNode->next = head;
    head = newNode;

    // Display the linked list
    Node* current = head;
    while (current != NULL) {
        cout << current->data << " ";
        current = current->next;
    }

    return 0;
}