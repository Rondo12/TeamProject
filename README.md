# CSCI 115 Term Project

Part 1 compares theoretical and measured performance of 8 sorting algorithms. Part 2 solves two-sum by brute force and an efficient method.

## Team
- Ronnie Pabelonio
- Shayan Gohar
- Bryan Vang
- Harnoor Hans
- Matthew Silva

## Language and environment
- C++11, std library
- g++ 16.2.0 (MSYS2 UCRT64)
- Windows 11

## Layout
```
README.md
part1_sorting/
  src/     sorts.h, sorts.cpp (8 sorts), main.cpp (benchmark)
  tests/   test_sorts.cpp (correctness test)
  data/    medians.csv (median results of our run)
part2_twosum/
  src/     twoSum.h, twoSum.cpp (both solutions), twoSumMain.cpp (examples)
  tests/   test_twosum.cpp
```

No program takes parameters.

## Part 1: sorting
Run from `part1_sorting/`.

Benchmark:
```
g++ -O2 -static "-Wl,--stack,268435456" -o sortbench src/main.cpp src/sorts.cpp
./sortbench
```
Writes one row per run to `results.csv`: `algorithm,input,n,rep,time_ms,comparisons`. Comparisons are 0 for counting and radix sort. Takes about 5 minutes. Prints `ERROR` and stops if any output is unsorted.

Test:
```
g++ -O2 -static -o test_sorts tests/test_sorts.cpp src/sorts.cpp
./test_sorts
```
Runs all 8 sorts on sorted, reversed, random and equal input, n from 0 to 1001. Checks each output is sorted and holds the input's values. Prints `all tests passed` or the failing cases.

`data/medians.csv` summarizes our raw results (not included): median time and comparisons of the 5 runs per (algorithm, input, n).

## Part 2: two-sum
Run from `part2_twosum/`.

Solutions:
- `twoSumBruteForce` checks every pair. O(n^2).
- `twoSumSingleHash` makes one pass. It looks up each element's complement (target minus the element) in a hash map of the elements before it. O(n) expected.

Examples:
```
g++ -O2 -static -o twosum src/twoSum.cpp src/twoSumMain.cpp
./twosum
```
Runs both solutions on 4 example arrays, brute force first. Prints a pair's indices, or `[]` if none:
```
[0, 1]
[0, 1]
[0, 1]
[0, 1]
[0, 4]
[0, 4]
[], No solutions Found.
[], No solutions Found.
```

Test:
```
g++ -O2 -static -o test_twosum tests/test_twosum.cpp src/twoSum.cpp
./test_twosum
```
Runs 8 cases on each solution, including empty input, no pair, and a pair only at the end. Prints `pass` or `FAIL` per case, then `all tests passed` if none fail.

## Notes
- Input values lie in [0, n-1].
- Input types: `sorted`, `reversed`, `random` (uniform, with repeats), `equal` (all n/2), `mergeworst` (forces max merge sort comparisons).
- Every algorithm sorts a copy of the same input. Fixed seeds make reruns build the same arrays.
- Each (algorithm, input, n) runs 5 times; the report uses the median.
- Sizes double each step: 4000 to 64000 for O(n^2) cases, 16000 to 16384000 for the rest.
- Quicksort uses a median-of-three pivot and the CLRS partition. It recurses n deep on `equal` input, hence the 256 MB stack.
- `-static` avoids a mismatched libstdc++ DLL on Windows that crashes at startup.
- PowerShell needs the quotes around `-Wl,--stack,268435456`.
- Linux and macOS: drop `-static` and `--stack`. If quicksort crashes, run `ulimit -s unlimited`.
- Comparison sort times include the cost of counting comparisons.
- Times depend on the machine. (Times were taken on a machine with a Ryzen 7 9800X3D, 32 GB DDR5-6400).
- 88 of 1840 runs take under 50 µs, mostly O(n) insertion and bubble sort cases at small n.
