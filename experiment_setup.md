# Experimental setup

## Machine
- CPU: AMD Ryzen 7 9800X3D, 8 cores, 16 threads, 4.7 GHz max
- Cache: 80 KB L1 and 1 MB L2 per core, 96 MB shared L3 (3D V-Cache)
- RAM: 32 GB DDR5-6400 (2 x 16 GB)
- OS: Windows 11 Home 64-bit (10.0.26200), Balanced power plan
- Compiler: g++ 16.2.0 (MSYS2) with `-O2 -static -Wl,--stack,268435456`

We rebooted the PC before the run and kept other programs closed. The benchmark is single threaded and runs one sort at a time.

## Timing mechanism
The program reads `chrono::steady_clock` right before and right after each sort call, so the time covers only the sort. Input generation, copying and the sortedness check happen outside the timed region. Each sort gets a fresh copy of the input. The comparison sorts increment a counter on every key comparison, and that cost is part of their measured time.

## Repetitions
Each (algorithm, input type, n) runs 5 times. The full benchmark takes about 4 min 45 s.

## Reported time
We report the median of the 5 runs. An OS interruption can slow a single run, and the median ignores it. The 5 random inputs are also different arrays, so the median gives a typical value for that size. `results.csv` keeps all 5 runs.

## Input selection
All values lie in [0, n-1].

| Input | Contents | Purpose |
|---|---|---|
| `sorted` | 0, 1, ..., n-1 | best case for insertion, bubble |
| `reversed` | n-1, ..., 1, 0 | worst case for insertion, bubble |
| `random` | uniform random in [0, n-1], with repeats | average case for all |
| `equal` | all values n/2 | best case for heapsort, worst case for quicksort |
| `mergeworst` | permutation built so every merge alternates sides | worst case for merge sort |

The random input uses `rand()` with a fixed seed, so a rerun produces the same arrays. Each of the 5 runs has its own seed and therefore a different random array. The other four inputs are identical in every run.

## Same inputs for all algorithms
Yes. For each (input type, n, run) the program builds one array, and every algorithm sorts its own copy of it.

## Input sizes
Sizes double at each step, which spaces the points evenly on a log scale in the time / f(n) plots. Each case gets a size range that fits its expected growth.

| Cases | Sizes |
|---|---|
| O(n^2): selection on all inputs, insertion and bubble on `reversed` `random` `mergeworst`, quicksort on `equal` | 4000, 8000, 16000, 32000, 64000 |
| all others, including O(n) best cases of insertion and bubble | 16000, 32000, 64000, ..., 8192000, 16384000 |

The O(n^2) cases stop at 64000, where the slowest run (selection sort) takes about 3.2 s. The ranges start at 4000 and 16000 because smaller sizes finished in a few microseconds on this CPU, close to the timer's precision. Even so, 88 of 1840 runs take under 50 microseconds. Almost all are the O(n) cases of insertion and bubble sort at the 4 smallest sizes, and those cases take several ms at the largest sizes.

An array of 16384000 ints is 64 MB. Merge, counting and radix sort also allocate a second array of that size, so at the largest sizes their data exceeds the 96 MB L3 cache. Radix sort needs 8 decimal digits for values above 9999999, one more than for smaller values.
