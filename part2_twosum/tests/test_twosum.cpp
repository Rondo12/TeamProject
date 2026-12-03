// test for two-sum
// each case lists input, target and whether a pair exists

#include <iostream>
#include <vector>
#include <string>
#include "../src/twoSum.h"

using namespace std;

int failures = 0;

// found pair must be two different indices that add to target
template <typename TwoSumFunction>
void check(string name, TwoSumFunction twoSum, vector<int> s, int target, bool expected)
{
    vector<int> r = twoSum(s, target);
    bool ok;
    if (expected) {
        int n = s.size();
        ok = r.size() == 2 && r[0] >= 0 && r[0] < r[1] && r[1] < n
             && s[r[0]] + s[r[1]] == target;
    } else {
        ok = r.empty();
    }
    cout << (ok ? "pass " : "FAIL ") << name << endl;
    if (!ok)
        failures++;
}

int main()
{
    check("first two", twoSumBruteForce, {2, 7, 11, 15}, 9, true);
    check("equal values", twoSumBruteForce, {3, 3}, 6, true);
    check("negatives", twoSumBruteForce, {-10, -3, 4, 8, 12}, 2, true);
    check("last pair only", twoSumBruteForce, {1, 2, 3, 4}, 7, true);
    check("zeros", twoSumBruteForce, {0, 0}, 0, true);
    check("no pair", twoSumBruteForce, {1, 2, 3}, 100, false);
    check("no self pair", twoSumBruteForce, {5}, 10, false);
    check("empty", twoSumBruteForce, {}, 5, false);

    check("first two", twoSumSingleHash, {2, 7, 11, 15}, 9, true);
    check("equal values", twoSumSingleHash, {3, 3}, 6, true);
    check("negatives", twoSumSingleHash, {-10, -3, 4, 8, 12}, 2, true);
    check("last pair only", twoSumSingleHash, {1, 2, 3, 4}, 7, true);
    check("zeros", twoSumSingleHash, {0, 0}, 0, true);
    check("no pair", twoSumSingleHash, {1, 2, 3}, 100, false);
    check("no self pair", twoSumSingleHash, {5}, 10, false);
    check("empty", twoSumSingleHash, {}, 5, false);

    if (failures == 0)
        cout << "all tests passed" << endl;
    return failures == 0 ? 0 : 1;
}
