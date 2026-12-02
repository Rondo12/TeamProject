# CSCI 115 Term Project

Part 1: theory vs measured performance of 8 sorting algorithms.
Part 2: two-sum, brute force and efficient.

## Team
- Ronnie Pabelonio
- Shayan Gohar
- Bryan Vang
- Harnoor Hans
- Matthew Silva

## Language and environment
- C++11 or later, standard library only
- Built and tested with g++ 16.2.0 (MSYS2 UCRT64) on Windows 11
- No sorting library calls; all sorts are our own code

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

## Part 1: sorting
Run from `part1_sorting/`.

Benchmark:
```
g++ -O2 -static "-Wl,--stack,268435456" -o sortbench src/main.cpp src/sorts.cpp
./sortbench
```
- No parameters
- Writes `results.csv` to the current folder, one row per run:
  `algorithm,input,n,rep,time_ms,comparisons`
- Comparisons are 0 for counting and radix sort
- Prints progress; takes about 5 minutes on our machine
- Stops with `ERROR` if any output is not sorted

Test:
```
g++ -O2 -static -o test_sorts tests/test_sorts.cpp src/sorts.cpp
./test_sorts
```
- No parameters
- Runs all 8 sorts on sorted, reversed, random and equal input, n from 0 to 1001
- Checks output is sorted and holds the same values as input
- Prints `all tests passed`, or each failing case

`data/medians.csv`: median time and comparisons of the 5 runs per (algorithm, input, n), from the run in our report.

## Part 2: two-sum
Run from `part2_twosum/`.

Examples:
```
g++ -O2 -static -o twosum src/twoSum.cpp src/twoSumMain.cpp
./twosum
```
- No parameters
- Prints the indices of the pair for 4 example arrays, or `[]` if none

Expected output:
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
- No parameters
- 8 cases, including no pair, empty input and a pair at the end
- Prints `pass` or `FAIL` per case, then `all tests passed`

TODO: efficient solution.

## Graphs
TODO: plotting script, run command, and where the images go.

## Notes
- Input values lie in [0, n-1]
- Input types: `sorted`, `reversed`, `random` (uniform, with repeats), `equal` (all n/2), `mergeworst` (permutation that forces max merge sort comparisons)
- Every algorithm sorts a copy of the same input; seeds are fixed per (input, n, run), so reruns build the same arrays
- 5 runs per (algorithm, input, n); the report uses the median
- Sizes double each step: 4000 to 64000 for O(n^2) cases, 16000 to 16384000 for the rest
- Quicksort: median of three pivot, CLRS partition; O(n^2) with n-deep recursion on `equal` input, hence the 256 MB stack
- `-static` avoids a mismatched libstdc++ DLL on Windows (crash at startup)
- PowerShell needs the quotes around `-Wl,--stack,268435456`
- Linux and macOS: drop `-static` and the `--stack` flag; raise the stack with `ulimit -s unlimited` if quicksort crashes
- The comparison counter is part of the measured time for comparison sorts
- Times depend on the machine; ours: Ryzen 7 9800X3D, 32 GB DDR5-6400
- 88 of 1840 runs take under 50 µs, mostly the O(n) cases of insertion and bubble sort at small n
- Raw `results.csv` is not included
