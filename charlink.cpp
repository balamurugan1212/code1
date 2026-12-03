//create linklist for chracter
#include <iostream>
using namespace std;

struct Node {
    char data;
    Node* next;
};
int main() {
    Node* head = nullptr;
    Node* second = nullptr;
    Node*thrid = nullptr;

    char input;
    cout << "Enter characters (enter '.' to stop): ";
    while (true) {
        cin >> input;
        if (input == '.') {
            break;
        }
        Node* newNode = new Node();
        newNode->data = input;
        newNode->next = nullptr;

        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
    }

    // Print the linked list
    cout << "Linked list of characters: ";
    Node* current = head;
    while (current != nullptr) {
        cout << current->data << " ";
        current = current->next;
    }
    cout << endl;

    // Free the allocated memory
    current = head;
    while (current != nullptr) {
        Node* temp = current;
        current = current->next;
        delete temp;
    }

    return 0;
}    