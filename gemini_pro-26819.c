//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of Fibonacci numbers to generate
#define NUM_FIB 100

// Define the size of the histogram bins
#define BIN_SIZE 10

// Generate a random Fibonacci number
int fib(int n) {
  if (n <= 1) {
    return n;
  } else {
    return fib(n - 1) + fib(n - 2);
  }
}

// Generate a histogram of the Fibonacci numbers
void histogram(int *fibs) {
  int bins[BIN_SIZE] = {0};

  // Count the number of Fibonacci numbers in each bin
  for (int i = 0; i < NUM_FIB; i++) {
    int bin = fibs[i] / BIN_SIZE;
    bins[bin]++;
  }

  // Print the histogram
  printf("Fibonacci Histogram:\n");
  for (int i = 0; i < BIN_SIZE; i++) {
    printf("%d-%d: %d\n", i * BIN_SIZE, (i + 1) * BIN_SIZE - 1, bins[i]);
  }
}

// Main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate the Fibonacci numbers
  int fibs[NUM_FIB];
  for (int i = 0; i < NUM_FIB; i++) {
    fibs[i] = fib(i);
  }

  // Generate the histogram
  histogram(fibs);

  return 0;
}