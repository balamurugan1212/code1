//Create two arrays and take elements from the user
//Reverse and display both arrays
//Search for a given element in the first ar
//Delete an element from a given position in the first array and display the array
//Concatenate both arr1 and arr2.
// Display the final concatenated array.

#include<iostream>
using namespace std;
int main()
{
    int arr1[5], arr2[5];
    cout << "Enter elements for array 1: ";
    for(int i = 0; i < 5; i++)
    {
        cin >> arr1[i];
    }
    cout << "Enter elements for array 2: ";
    for(int i = 0; i < 5; i++)
    {
        cin >> arr2[i];
    }
    cout << "Reversed array 1: ";
    for(int i = 4; i >= 0; i--)
    {
        cout << arr1[i] << " ";
    }
    cout << endl;
    cout << "Reversed array 2: ";
    for(int i = 4; i >= 0; i--)
    {
        cout << arr2[i] << " ";
    }
    cout << endl;
    int ser;
    cout << "Enter element to search in array 1: ";
    cin >>ser;
    int found = false;
    for(int i = 0; i < 5; i++)
    {
        if(arr1[i] == ser)
        {
            found = true;
            break;
        }
    }
    if(found)
    {
        cout << "Element found in array 1." << endl;
    }
    else
    {
        cout << "Element not found in array 1." << endl;
    }
    int del_po;
    cout << "Enter position of element to delete in array 1: ";
    cin >> del_po;
    if(del_po >= 0 && del_po < 5)
    {
        for(int i = del_po; i < 4; i++)
        {
            arr1[i] = arr1[i + 1];
        }
        cout << "Element deleted from array 1." << endl;
    }
    else
    {
        cout << "Invalid position." << endl;
    }
    cout << "Array 1 after deletion: ";
    for(int i = 0; i < 4; i++)
    {
        cout << arr1[i] << " ";
    }
    cout << endl;
    cout << "Concatenated array: ";
    for(int i = 0; i < 4; i++)
    {
        cout << arr1[i] << " ";
    }   
    for(int i = 0; i < 5; i++)
    {
        cout << arr2[i] << " ";
    }
    

    return 0;

    
}