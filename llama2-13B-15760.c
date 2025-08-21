//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: grateful
// Grateful Benchmarking Example Program

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITERATIONS 100000
#define MAX_ARRAY_SIZE 1000

int main() {

  // Initialize variables
  int i, j, k;
  int array[MAX_ARRAY_SIZE];
  clock_t start, end;

  // Create a random array
  for (i = 0; i < MAX_ARRAY_SIZE; i++) {
    array[i] = rand() % 10;
  }

  // Benchmarking loop
  for (i = 0; i < MAX_ITERATIONS; i++) {

    // Access elements randomly
    for (j = 0; j < MAX_ARRAY_SIZE; j++) {
      k = rand() % MAX_ARRAY_SIZE;
      array[k] = array[j];
    }

    // Measure time
    start = clock();
    for (j = 0; j < MAX_ARRAY_SIZE; j++) {
      array[j] = array[j];
    }
    end = clock();

    // Print time
    printf("Iteration %d took %f milliseconds\n", i, (end - start) / CLOCKS_PER_SEC);
  }

  // Print average time
  double avg_time = 0;
  for (i = 0; i < MAX_ITERATIONS; i++) {
    avg_time += (end - start) / CLOCKS_PER_SEC;
  }
  avg_time /= MAX_ITERATIONS;
  printf("Average time: %f milliseconds\n", avg_time);

  return 0;
}