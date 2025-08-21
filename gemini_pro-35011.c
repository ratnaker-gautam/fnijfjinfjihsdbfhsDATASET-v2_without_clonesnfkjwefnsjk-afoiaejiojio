//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <inttypes.h>
#include <time.h>
#include <assert.h>

// Introspection: A program that analyzes its own performance.
// This program measures the execution time of a given function.

// The function to be measured.
int64_t target_function(int64_t n) {
  int64_t sum = 0;
  for (int64_t i = 0; i < n; i++) {
    sum += i;
  }
  return sum;
}

// Measures the execution time of the target function.
int64_t measure_execution_time(int64_t n) {
  clock_t start = clock();
  int64_t result = target_function(n);
  clock_t end = clock();
  return end - start;
}

// Prints the execution time of the target function.
void print_execution_time(int64_t n, int64_t execution_time) {
  printf("Execution time for n = %" PRId64 ": %" PRId64 " ms\n", n, execution_time);
}

// Generates a table of execution times for different values of n.
void generate_execution_time_table(int64_t min_n, int64_t max_n, int64_t step_n) {
  for (int64_t n = min_n; n <= max_n; n += step_n) {
    int64_t execution_time = measure_execution_time(n);
    print_execution_time(n, execution_time);
  }
}

int main() {
  // Define the range of n values to be tested.
  int64_t min_n = 1000000;
  int64_t max_n = 10000000;
  int64_t step_n = 1000000;

  // Generate the table of execution times.
  generate_execution_time_table(min_n, max_n, step_n);

  return 0;
}