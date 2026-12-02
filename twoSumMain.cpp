//twoSum main.cpp
#include "two_sum.h"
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

vector<int> nums1 = {2, 7, 11, 15};
    vector<int> test1 = twoSum(nums1, 9);
    printResult(test1);

    vector<int> nums2 = {3, 3};
    vector<int> test2 = twoSum(nums2, 6);
    printResult(test2);

    vector<int> nums3 = {-10, -3, 4, 8, 12};
    vector<int> test3 = twoSum(nums3, 2);
    printResult(test3);

    vector<int> nums4 = {1, 2, 3};
    vector<int> test4 = twoSum(nums4, 100);
    printResult(test4);

    return 0;
    return 0;
}
