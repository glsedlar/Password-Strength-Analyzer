# Password-Strength-Analyzer
Program takes an array of passwords and returns the number of passwords in each strength category (Very Strong, Strong, Medium, Weak).


To compile baseline version:
gcc baseline.c -o baseline.exe
./baseline.exe

To compile optimized version: 
gcc optimized.c -o optimized.exe
./optimized.exe


Run benchmarks:
To run comparison tests on each version, change the global variable NUMBER_PASSWORDS.
This variable controls how many passwords will be analyzed in each run.


Expected Output:

STRENGTH ANALYSIS

Weak: 14
Medium: 790
Strong: 2187
Very Strong: 7009

Execution Time: 11.000000 milliseconds


Performance Results:
Input Size:                         Speedup Ratio:
100000                              3.94x
1000000                             3.15x
10000000                            3.11x  
100000000                           4.97x