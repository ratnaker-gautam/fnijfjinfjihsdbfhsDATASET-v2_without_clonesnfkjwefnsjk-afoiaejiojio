//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_ITERATIONS 1000000
#define MAX_FIB_NUMBER 10000000000000000000

typedef unsigned long long int fib_number;

int main() {
  // Seed random number generator
  srand(time(NULL));

  // Initialize Fibonacci sequence
  fib_number fib_sequence[2] = {0, 1};

  // Initialize graphics
  printf("\033[2J\033[H"); // Clear screen
  printf("\033[38;2;0;255;0m"); // Set text color to green

  // Main loop
  for (int i = 0; i < MAX_ITERATIONS; i++) {
    // Calculate next Fibonacci number
    fib_number next_fib = fib_sequence[0] + fib_sequence[1];

    // Check if Fibonacci number exceeds maximum value
    if (next_fib > MAX_FIB_NUMBER) {
      break;
    }

    // Update Fibonacci sequence
    fib_sequence[0] = fib_sequence[1];
    fib_sequence[1] = next_fib;

    // Generate random coordinates
    int x = rand() % 100;
    int y = rand() % 100;

    // Calculate radius based on Fibonacci number
    int radius = sqrt(fib_sequence[1]);

    // Draw circle
    printf("\033[%d;%dH\033[48;2;%d;%d;%dm  ", x, y, rand() % 256, rand() % 256, rand() % 256);

    // Wait for a short time
    usleep(1000);
  }

  // Reset text color
  printf("\033[0m");

  return 0;
}