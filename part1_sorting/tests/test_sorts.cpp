// correctness test for all 8 sorts
// output must be sorted and hold the same values as input

#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include "../src/sorts.h"

using namespace std;

struct Algorithm {
    string name;
    void (*sort)(vector<int>&);
};

const Algorithm ALGORITHMS[] = {
    {"insertion", insertionSort},
    {"selection", selectionSort},
    {"bubble",    bubbleSort},
    {"merge",     mergeSort},
    {"quick",     quickSort},
    {"heap",      heapSort},
    {"counting",  countingSort},
    {"radix",     radixSort},
};
const int NUM_ALGORITHMS = 8;

const int SIZES[] = {0, 1, 2, 3, 10, 100, 1001};
const int NUM_SIZES = 7;

const string INPUT_TYPES[] = {"sorted", "reversed", "random", "equal"};
const int NUM_INPUT_TYPES = 4;

// values in [0, n-1]
vector<int> makeInput(string type, int n)
{
    vector<int> a(n);
    for (int i = 0; i < n; i++) {
        if (type == "sorted")
            a[i] = i;
        else if (type == "reversed")
            a[i] = n - 1 - i;
        else if (type == "random")
            a[i] = rand() % n;
        else
            a[i] = n / 2;
    }
    return a;
}

bool isSorted(vector<int>& a)
{
    for (int i = 1; i < (int)a.size(); i++)
        if (a[i - 1] > a[i])
            return false;
    return true;
}

// true if a and b hold the same values
// values in [0, n-1]
bool sameValues(vector<int>& a, vector<int>& b)
{
    int n = a.size();
    vector<int> count(n, 0);
    for (int i = 0; i < n; i++) {
        count[a[i]]++;
        count[b[i]]--;
    }
    for (int i = 0; i < n; i++)
        if (count[i] != 0)
            return false;
    return true;
}

int main()
{
    srand(1);
    int failures = 0;

    for (int k = 0; k < NUM_ALGORITHMS; k++) {
        int passed = 0;
        for (int t = 0; t < NUM_INPUT_TYPES; t++) {
            for (int s = 0; s < NUM_SIZES; s++) {
                vector<int> input = makeInput(INPUT_TYPES[t], SIZES[s]);
                vector<int> a = input;
                ALGORITHMS[k].sort(a);
                if (a.size() == input.size() && isSorted(a) && sameValues(input, a)) {
                    passed++;
                } else {
                    cout << "FAIL " << ALGORITHMS[k].name << " " << INPUT_TYPES[t]
                         << " n=" << SIZES[s] << endl;
                    failures++;
                }
            }
        }
        cout << ALGORITHMS[k].name << ": " << passed << " of "
             << NUM_INPUT_TYPES * NUM_SIZES << " passed" << endl;
    }

    if (failures == 0)
        cout << "all tests passed" << endl;
    return failures == 0 ? 0 : 1;
}
