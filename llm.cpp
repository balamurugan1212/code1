
#include<iostream>
using namespace std;

int main()
{
    int num;
    int count = 0;

    cout << "Enter a number: ";
    cin >> num;

    while(num != 0)
    {
        if(num % 2 == 0)
        {
            cout << num << " is even" << endl;
            num = num / 2;
        }
        else
        {
            cout << num << " is odd" << endl;
            num = num - 1;
        }

        count++;
    }

    cout << "Total steps: " << count << endl;

    return 0;
}
