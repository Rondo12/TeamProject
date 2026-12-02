#include "twoSum.h"

using namespace std;

// brute force solution
// checks every pair i < j until one adds to target
vector<int> twoSumBruteForce(const vector<int>& s, int target) {
    int n = s.size();
    for (int i = 0; i < n; i++) {
        // pairs s[i] with every element after it
        for (int j = i + 1; j < n; j++) {
            if (target == s[i] + s[j]) {
                return {i, j};
            }
        }
    }
    return {}; // no pair found
}
