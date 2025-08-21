//GEMINI-pro DATASET v1.0 Category: Benchmarking ; Style: immersive
#include <time.h>
#include <stdio.h>
#include <stdlib.h>

// Original unoptimized function
int original_function(int n) {
  int sum = 0;
  for (int i = 0; i < n; i++) {
    sum += i;
  }
  return sum;
}

// Optimized function using parallel reduction
int optimized_function(int n) {
  int sum = 0;
  #pragma omp parallel for reduction(+: sum)
  for (int i = 0; i < n; i++) {
    sum += i;
  }
  return sum;
}

int main() {
  int n = 1000000;
  struct timespec start, end;

  // Benchmark original function
  clock_gettime(CLOCK_MONOTONIC, &start);
  original_function(n);
  clock_gettime(CLOCK_MONOTONIC, &end);

  // Calculate elapsed time for original function
  double original_time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

  // Benchmark optimized function
  clock_gettime(CLOCK_MONOTONIC, &start);
  optimized_function(n);
  clock_gettime(CLOCK_MONOTONIC, &end);

  // Calculate elapsed time for optimized function
  double optimized_time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

  // Calculate speedup
  double speedup = original_time / optimized_time;

  // Print results
  printf("Original function time: %.9f seconds\n", original_time);
  printf("Optimized function time: %.9f seconds\n", optimized_time);
  printf("Speedup: %.2fx\n", speedup);

  return 0;
}