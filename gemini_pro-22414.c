//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: imaginative
#include <stdio.h>

// Define the maximum number of Fibonacci numbers to generate
#define MAX_FIB 100

// Generate the Fibonacci sequence using a recursive function
int fibonacci(int n) {
  if (n <= 1) {
    return n;
  } else {
    return fibonacci(n - 1) + fibonacci(n - 2);
  }
}

// Visualize the Fibonacci sequence using a bar chart
void visualize_fibonacci(int n) {
  // Create an array to store the Fibonacci numbers
  int fib_array[n];

  // Generate the Fibonacci numbers
  for (int i = 0; i < n; i++) {
    fib_array[i] = fibonacci(i);
  }

  // Find the maximum Fibonacci number
  int max_fib = 0;
  for (int i = 0; i < n; i++) {
    if (fib_array[i] > max_fib) {
      max_fib = fib_array[i];
    }
  }

  // Print the bar chart
  for (int i = 0; i < n; i++) {
    // Calculate the number of stars to print for each Fibonacci number
    int num_stars = (int) ((float) fib_array[i] / max_fib * 80);

    // Print the stars
    for (int j = 0; j < num_stars; j++) {
      printf("*");
    }

    // Print a newline character
    printf("\n");
  }
}

int main() {
  // Generate and visualize the Fibonacci sequence
  visualize_fibonacci(MAX_FIB);

  return 0;
}