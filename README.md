# Banker's algorithm • explain a safety decision

Build from the repository root with a C++17 compiler and POSIX threads. The scenario mode reads standard input and bypasses the simulator, event logs and random initialization.

```sh
g++ -std=c++17 -pthread maincode.cpp -o banker
./banker --explain < safe.txt
```

Expected trace

```text
P1 need [1 0] <= work [1 0] + release [1 0] -> [2 0]
P0 need [2 0] <= work [2 0] + release [0 1] -> [2 1]
SAFE | completion order: P1 P0
```

The first line of the input gives process count (1–256) and resource count (1–64). Next supply available units, then one allocation vector followed by one maximum vector per process. Whitespace separates nonnegative integers. Processes and resources are numbered from zero. Need is maximum minus allocation.

P0 must wait for P1 to finish. The check scans in input order and revisits skipped jobs until no further process can finish. It uses a private working balance and never records simulated completions as actual allocations.

Try `./banker --explain < blocked.txt`. P2 releases one unit of R1. P0 still needs one more R1 and P1 needs one more R0. The output ends with

```text
UNSAFE | completion order: P2
P0 short: R1=1
P1 short: R0=1
```

Unsafe means the maximum claims cannot all be guaranteed from this snapshot. Actual deadlock depends on future requests. Exit codes are 0 for safe, 1 for unsafe and 2 for invalid input.

Run `python3 test_safety.py` after building for five offline tests including exhaustive ordering checks for two jobs with binary allocations, needs and availability.

Run `./banker` and choose 1 for the same explanation on current simulator state. Choose 23 to exit. The interactive simulator writes local logs. Some advanced menu actions remain placeholders. [Original project notes and attribution](README.txt) describe the broader design. Use the build command above for the current source layout.
