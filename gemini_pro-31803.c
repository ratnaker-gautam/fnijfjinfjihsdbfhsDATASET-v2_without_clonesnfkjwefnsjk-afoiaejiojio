//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: automated
#include <stdio.h>
#include <stdlib.h>

#define MAX_FIB_NUMBERS 100

// Function to calculate the nth Fibonacci number
int fibonacci(int n) {
  if (n == 0 || n == 1) {
    return 1;
  } else {
    return fibonacci(n - 1) + fibonacci(n - 2);
  }
}

// Function to print the Fibonacci sequence up to the nth number
void print_fibonacci(int n) {
  for (int i = 0; i < n; i++) {
    printf("%d ", fibonacci(i));
  }
  printf("\n");
}

// Function to visualize the Fibonacci sequence graphically
void visualize_fibonacci(int n) {
  // Create a 2D array to store the Fibonacci numbers
  int fib_array[n][n];

  // Initialize the array with 0s
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      fib_array[i][j] = 0;
    }
  }

  // Populate the array with the Fibonacci numbers
  for (int i = 0; i < n; i++) {
    fib_array[i][0] = fibonacci(i);
  }

  // Print the array
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      printf("%d ", fib_array[i][j]);
    }
    printf("\n");
  }
}

int main() {
  int n;

  printf("Enter the number of Fibonacci numbers to generate: ");
  scanf("%d", &n);

  printf("The Fibonacci sequence up to the %dth number is: ", n);
  print_fibonacci(n);

  printf("The graphical representation of the Fibonacci sequence is: \n");
  visualize_fibonacci(n);

  return 0;
}