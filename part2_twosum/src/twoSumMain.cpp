// twoSumMain.cpp
#include "twoSum.h"
#include <iostream>
#include <vector>

using namespace std;

// prints the results for testing
void printAnswer(const vector<int>& solutionIndex) {
    if (solutionIndex.size() != 2) {
        cout << "[], No solutions Found.\n";
        return;
    }
    cout << "[" << solutionIndex[0] << ", " << solutionIndex[1] << "]\n";
}

int main() {
    // test 1, solution is 2 + 7 so index 0 and 1
    vector<int> nums1 = {2, 7, 11, 15};
    vector<int> test1 = twoSumBruteForce(nums1, 9);
    printAnswer(test1);
    vector<int> testEff1 = twoSumSingleHash(nums1, 9);
    printAnswer(testEff1);

    // test 2, solution is 3 + 3 so index 0 and 1
    vector<int> nums2 = {3, 3};
    vector<int> test2 = twoSumBruteForce(nums2, 6);
    printAnswer(test2);
    vector<int> testEff2 = twoSumSingleHash(nums2, 6);
    printAnswer(testEff2);

    // test 3, solution is -10 + 12 so index 0 and 4
    vector<int> nums3 = {-10, -3, 4, 8, 12};
    vector<int> test3 = twoSumBruteForce(nums3, 2);
    printAnswer(test3);
    vector<int> testEff3 = twoSumSingleHash(nums3, 2);
    printAnswer(testEff3);

    // test 4, no two numbers in nums4 add to 100
    vector<int> nums4 = {1, 2, 3};
    vector<int> test4 = twoSumBruteForce(nums4, 100);
    printAnswer(test4);
    vector<int> testEff4 = twoSumSingleHash(nums4, 100);
    printAnswer(testEff4);

    return 0;
}
