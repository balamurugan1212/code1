//Given two arrays 10, 20, 30, 30, 40, 20, delete all the concatenation? Display the given element.
#include<iostream>
using namespace std;
int main()
{
    int arr1[5] = {10, 20, 30, 25, 40};
    int arr2[5] = {20, 50, 60, 70, 80};
    int n1 = sizeof(arr1) / sizeof(arr1[0]);
    int n2 = sizeof(arr2) / sizeof(arr2[0]);
    int n3 = n1 + n2;
    int arr3[n3];
    
    
    for(int i = 0; i < n1; i++)
        arr3[i] = arr1[i];
    for(int i = 0; i < n2; i++)
        arr3[n1 + i] = arr2[i];
    
    
    cout << "Concatenated Array: ";
    for(int i = 0; i < n3; i++)
        cout << arr3[i] << " ";
    
    return 0;
}