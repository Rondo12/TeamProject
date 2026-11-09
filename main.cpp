// benchmark driver
// writes one row per run to results.csv

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <cstdlib>
#include "sorts.h"

using namespace std;

const int REPS = 5;

const int SIZES[] = {4000, 8000, 16000, 32000, 64000, 128000, 256000,
                     512000, 1024000, 2048000, 4096000, 8192000, 16384000};
const int NUM_SIZES = 13;

// O(n^2) cases use 4000 to 64000
// faster cases use 16000 to 16384000
const int SLOW_MAX = 64000;
const int FAST_MIN = 16000;

const string INPUT_TYPES[] = {"sorted", "reversed", "random", "equal", "mergeworst"};
const int NUM_INPUT_TYPES = 5;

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

// true if algorithm is O(n^2) on this input
// these use small sizes only
bool isQuadratic(string name, string type)
{
    if (name == "selection")
        return true;
    if (name == "insertion" || name == "bubble")
        return type != "sorted" && type != "equal";
    if (name == "quick")
        return type == "equal";
    return false;
}

// input generation
// values in [0, n-1]

int randomInRange(int lo, int hi)
{
    long long r = (long long)rand() * (RAND_MAX + 1LL) + rand();
    return lo + (int)(r % (hi - lo + 1));
}

// rearranges sorted a to force max merge sort comparisons
// left half gets even positions
// right half gets odd positions
void makeMergeWorst(vector<int>& a)
{
    int n = a.size();
    if (n <= 1)
        return;
    vector<int> left, right;
    for (int i = 0; i < n; i++) {
        if (i % 2 == 0)
            left.push_back(a[i]);
        else
            right.push_back(a[i]);
    }
    // merge sort left half has (n+1)/2 elements
    // same as number of even positions
    makeMergeWorst(left);
    makeMergeWorst(right);
    for (int i = 0; i < (int)left.size(); i++)
        a[i] = left[i];
    for (int i = 0; i < (int)right.size(); i++)
        a[left.size() + i] = right[i];
}

vector<int> makeInput(string type, int n)
{
    vector<int> a(n);
    if (type == "sorted") {
        for (int i = 0; i < n; i++)
            a[i] = i;
    } else if (type == "reversed") {
        for (int i = 0; i < n; i++)
            a[i] = n - 1 - i;
    } else if (type == "random") {
        for (int i = 0; i < n; i++)
            a[i] = randomInRange(0, n - 1);
    } else if (type == "equal") {
        for (int i = 0; i < n; i++)
            a[i] = n / 2;
    } else if (type == "mergeworst") {
        for (int i = 0; i < n; i++)
            a[i] = i;
        makeMergeWorst(a);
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

int main()
{
    ofstream out("results.csv");
    out << "algorithm,input,n,rep,time_ms,comparisons\n";

    for (int t = 0; t < NUM_INPUT_TYPES; t++) {
        string type = INPUT_TYPES[t];
        for (int s = 0; s < NUM_SIZES; s++) {
            int n = SIZES[s];

            for (int rep = 0; rep < REPS; rep++) {
                // same seed gives same input for every algorithm
                srand(t * 1000003 + n * 31 + rep);
                vector<int> input = makeInput(type, n);

                for (int k = 0; k < NUM_ALGORITHMS; k++) {
                    Algorithm alg = ALGORITHMS[k];
                    bool slow = isQuadratic(alg.name, type);
                    if (slow && n > SLOW_MAX)
                        continue;
                    if (!slow && n < FAST_MIN)
                        continue;

                    vector<int> a = input;
                    comparisons = 0;

                    auto start = chrono::steady_clock::now();
                    alg.sort(a);
                    auto stop = chrono::steady_clock::now();
                    double ms = chrono::duration<double, milli>(stop - start).count();

                    if (!isSorted(a)) {
                        cout << "ERROR: " << alg.name << " failed on " << type
                             << " n=" << n << endl;
                        return 1;
                    }

                    out << alg.name << "," << type << "," << n << "," << rep << ","
                        << ms << "," << comparisons << "\n";
                }
            }
            out.flush();
            cout << type << " n=" << n << " done" << endl;
        }
    }

    cout << "Wrote results.csv" << endl;
    return 0;
}
