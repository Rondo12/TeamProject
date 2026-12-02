// twoSum.h
#ifndef TWOSUM_H
#define TWOSUM_H

#include <vector>
#include <unordered_map>

using namespace std;

// returns indices {i, j} with s[i] + s[j] == target
// returns {} if no pair exists
vector<int> twoSumBruteForce(const vector<int>& s, int target);
vector<int> twoSumSingleHash(vector<int> num, int x);

#endif
