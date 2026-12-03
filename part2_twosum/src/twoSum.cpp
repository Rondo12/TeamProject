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

vector<int> twoSumSingleHash(vector<int> num, int x)
    {
        unordered_map<int, int> hashMap; //creates a hash mapping of all stored values
        for(int i = 0; i < num.size(); i++)
        {
            int complement = x - num[i]; //sets the complement to the difference of the target and the current hash value
            if(hashMap.find(complement) != hashMap.end()) //if the complement can be found before the end we enter
                return{hashMap[complement], i}; //returns complement and index

            hashMap[num[i]] = i;
        }

        return{}; //no pair found
    }
