#include<iostream>
using namespace std;
int main()
{
    int a1[]={10,30,50,70,90,};
    int a2[]={20,40,60,80,100};
    int  n1=5;
    int n2=5;
    int n3=n1+n2;
    int a3[n3];
    int i=0;
    int j=0;
    int k=0;
    while(i<n1 && j<n2)
    {
        if(a1[i]<a2[j])
        {
            a3[k]=a1[i];
            i++;
        }
        else
        {
            a3[k]=a2[j];
            j++;
        }
        k++;
    }
    while(i<n1)
    {
        a3[k]=a1[i];
        i++;
        k++;
    }
    while(j<n2)
    {
        a3[k]=a2[j];
        j++;
        k++;
    }
    cout<<"Merged array is: ";
    for(int i=0;i<n3;i++)
    {
        cout<<a3[i]<<" ";
    }
    return 0; 
}