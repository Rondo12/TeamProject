#include "twoSum.h"

using namespace std;

// brute force solution
// adds every possible pair in the array, then checks if a pair matches to return the answer

vector<int> twoSumBruteForce(const vector<int>& s, int target) {
        for (int i = 0; i < s.size(); i++) {
            for (int j = i + 1; j < s.size(); j++ ) { // searches through every possible combination i has before incremented
            if (target == s[i] + s[j]) {
                return {i , j};
                }
            }
        }
        return {}; // returns nothing if the answer is not found
    }

