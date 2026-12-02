//twoSum main.cpp
#include "twoSum.h"
#include <iostream>
#include <vector>

using namespace std;

// prints the results for testing
void printAnswer(const vector<int>& solutionIndex) {
    if (solutionIndex.size() != 2) {
        cout << "[], No solutions Found. \n";
        return;
    }
    cout << "[" << solutionIndex[0] << ", " << solutionIndex[1] << "]\n";
}

int main() {

    // test one, solution is 2 + 7 so index 0 and 1
vector<int> nums1 = {2, 7, 11, 15};
    vector<int> test1 = twoSumBruteForce(nums1, 9);
    printAnswer(test1);

    // test one, solution is 3 + 3 so index 0 and 1
    vector<int> nums2 = {3, 3};
    vector<int> test2 = twoSumBruteForce(nums2, 6);
    printAnswer(test2);
    
    // test one, solution is -10 + 12 so index 0 and 4
    vector<int> nums3 = {-10, -3, 4, 8, 12};
    vector<int> test3 = twoSumBruteForce(nums3, 2);
    printAnswer(test3);

    // test 4, no solution no two numbers int vector nums4 can add to 100
    vector<int> nums4 = {1, 2, 3};
    vector<int> test4 = twoSumBruteForce(nums4, 100);
    printAnswer(test4);

    return 0;
}
