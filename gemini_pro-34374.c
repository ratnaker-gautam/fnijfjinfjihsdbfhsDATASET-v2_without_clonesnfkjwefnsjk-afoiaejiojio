//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: grateful
#include <stdio.h>
#include <stdint.h>

// Let's create some funky Fibonacci visuals!
int main() {
  // First, let's get some space to work with
  const int width = 80, height = 25;
  int grid[height][width];

  // Initialize the grid to be filled with zeros
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      grid[y][x] = 0;
    }
  }

  // Now, let's create our Fibonacci sequence
  uint64_t fib[height];
  fib[0] = 0;
  fib[1] = 1;
  for (int i = 2; i < height; i++) {
    fib[i] = fib[i - 1] + fib[i - 2];
  }

  // Time to start drawing!
  for (int y = 0; y < height; y++) {
    // Get the width of the number as a string
    int num_width = 0;
    char num_str[256];
    sprintf(num_str, "%llu", fib[y]);
    while (num_str[num_width] != '\0') {
      num_width++;
    }

    // Center the number on the grid
    int left_margin = (width - num_width) / 2;

    // Add the number to the grid
    for (int x = left_margin; x < left_margin + num_width; x++) {
      grid[y][x] = num_str[x - left_margin] - '0';
    }
  }

  // Now, let's rotate and mirror the grid to get a more artsy look
  int new_grid[width][height];
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      new_grid[x][height - 1 - y] = grid[y][x];
    }
  }

  // Print the grid to the terminal
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      if (new_grid[y][x] == 0) {
        printf("  ");
      } else {
        printf("%d ", new_grid[y][x]);
      }
    }
    printf("\n");
  }

  return 0;
}