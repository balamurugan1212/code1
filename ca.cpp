//Number of Steps to Reduce a Number to Zero

#include <iostream>
using namespace std;
class Solution {
public:
    int numberOfSteps(int num) {
        int count = 0;
        while(num != 0)
        {
            if(num % 2 == 0)
            {
                num = num / 2;
            }
            else
            {
                num = num - 1;
            }
            count++;
        }
        return count;
    }
};

int main() {
    Solution solution;
    int num;
    cout << "Enter a number: ";
    cin >> num;
    int steps = solution.numberOfSteps(num);
    cout << "Total steps: " << steps << endl;
    return 0;
}