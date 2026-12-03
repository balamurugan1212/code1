//seartching
#include<iostream>
using namespace std;
struct Node{
    int data;
    Node* next;
};
int main(){
    Node* head = new Node();
    head->data = 10;
    head->next = new Node();
    head->next->data = 20;
    head->next->next = new Node();
    head->next->next->data = 30;
    head->next->next->next = nullptr;

    int searchValue = 20;
    Node* current = head;
    bool found = false;

    while(current != nullptr){
        if(current->data == searchValue){
            found = true;
            break;
        }
        current = current->next;
    }

    if(found){
        cout << "Value " << searchValue << " found in the linked list." << endl;
    } else {
        cout << "Value " << searchValue << " not found in the linked list." << endl;
    }



    return 0;
}