# CSCI 115 Term Project

Part 1 compares the theoretical and measured performance of 8 sorting algorithms. Part 2 solves the two-sum problem by brute force and with an efficient method.

## Team
- Ronnie Pabelonio
- Shayan Gohar
- Bryan Vang
- Harnoor Hans
- Matthew Silva

## Language and environment
The code is C++11 and uses only the standard library. We built and tested it with g++ 16.2.0 (MSYS2 UCRT64) on Windows 11. All 8 sorts are our own code and call no library sort.

## Layout
```
README.md
part1_sorting/
  src/     sorts.h, sorts.cpp (8 sorts), main.cpp (benchmark)
  tests/   test_sorts.cpp (correctness test)
  data/    medians.csv (median results of our run)
part2_twosum/
  src/     twoSum.h, twoSum.cpp, twoSumMain.cpp (examples)
  tests/   test_twosum.cpp
```

None of the programs take parameters.

## Part 1: sorting
Run these from `part1_sorting/`.

Benchmark:
```
g++ -O2 -static "-Wl,--stack,268435456" -o sortbench src/main.cpp src/sorts.cpp
./sortbench
```
`sortbench` writes one row per run to `results.csv` in the current folder, with columns `algorithm,input,n,rep,time_ms,comparisons`. Counting and radix sort make no comparisons, so their count is 0. A full run takes about 5 minutes on our machine. If a sort returns unsorted output, the program prints `ERROR` and stops.

Test:
```
g++ -O2 -static -o test_sorts tests/test_sorts.cpp src/sorts.cpp
./test_sorts
```
`test_sorts` runs all 8 sorts on sorted, reversed, random and equal input for n from 0 to 1001. Each output must be sorted and hold the same values as its input. The program prints `all tests passed`, or the cases that failed.

`data/medians.csv` holds the median time and comparison count of the 5 runs for each (algorithm, input, n), taken from the run our report uses.

## Part 2: two-sum
Run these from `part2_twosum/`.

Examples:
```
g++ -O2 -static -o twosum src/twoSum.cpp src/twoSumMain.cpp
./twosum
```
`twosum` prints the indices of a pair for each of 4 example arrays, or `[]` when no pair exists. Expected output:
```
[0, 1]
[0, 1]
[0, 4]
[], No solutions Found.
```

Test:
```
g++ -O2 -static -o test_twosum tests/test_twosum.cpp src/twoSum.cpp
./test_twosum
```
`test_twosum` runs 8 cases, including an empty array, an array with no pair, and an array whose only pair is its last two elements. It prints `pass` or `FAIL` for each case, then `all tests passed`.

TODO: efficient solution.

## Notes
- Input values lie in [0, n-1].
- The input types are `sorted`, `reversed`, `random` (uniform, with repeats), `equal` (every value n/2) and `mergeworst` (a permutation that forces the most merge sort comparisons).
- Every algorithm sorts a copy of the same input. Seeds are fixed per (input, n, run), so a rerun builds the same arrays.
- Each (algorithm, input, n) runs 5 times, and the report uses the median.
- Sizes double at each step, from 4000 to 64000 for the O(n^2) cases and from 16000 to 16384000 for the rest.
- Quicksort uses a median-of-three pivot and the CLRS partition. On `equal` input it takes O(n^2) time and recurses n levels deep, so the build sets a 256 MB stack.
- `-static` keeps Windows from loading a mismatched libstdc++ DLL, which crashes the program at startup.
- PowerShell needs the quotes around `-Wl,--stack,268435456`.
- On Linux and macOS, drop `-static` and the `--stack` flag. If quicksort crashes, raise the stack limit with `ulimit -s unlimited`.
- For the comparison sorts, the measured time includes the cost of counting comparisons.
- Times depend on the machine. Ours has a Ryzen 7 9800X3D and 32 GB of DDR5-6400.
- 88 of the 1840 runs take under 50 µs. Most of them are the O(n) cases of insertion and bubble sort at small n.
- We left out the raw `results.csv`; `data/medians.csv` summarizes it.
