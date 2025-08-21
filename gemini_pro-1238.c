//GEMINI-pro DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 25
#define DELAY 100000

int main() {
  // Initialize the Fibonacci sequence.
  int fib[2] = {0, 1};

  // Create a canvas for the visualization.
  char canvas[HEIGHT][WIDTH + 1];
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      canvas[i][j] = ' ';
    }
    canvas[i][WIDTH] = '\0';
  }

  // Loop forever, generating and visualizing the Fibonacci sequence.
  while (1) {
    // Calculate the next Fibonacci number.
    int nextFib = fib[0] + fib[1];

    // Update the Fibonacci sequence.
    fib[0] = fib[1];
    fib[1] = nextFib;

    // Draw the Fibonacci number on the canvas.
    int x = nextFib % WIDTH;
    int y = HEIGHT - 1 - (nextFib / WIDTH);
    canvas[y][x] = '*';

    // Print the canvas to the console.
    for (int i = 0; i < HEIGHT; i++) {
      printf("%s\n", canvas[i]);
    }

    // Sleep for a bit to slow down the visualization.
    usleep(DELAY);

    // Clear the canvas.
    for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        canvas[i][j] = ' ';
      }
      canvas[i][WIDTH] = '\0';
    }
  }

  return 0;
}