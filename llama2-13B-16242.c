//LLAMA2-13B DATASET v1.0 Category: Geometric algorithms ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the parameters of the spiral
#define N 100
#define R 1.5 // radius of the spiral
#define S 0.5 // step size of the spiral
#define A 0 // angle of the spiral (in degrees)

// Function to draw a square
void draw_square(int x, int y, int size) {
  // Draw the square boundaries
  for (int i = 0; i < 4; i++) {
    if (i & 1) {
      printf(" ");
    } else {
      printf("|");
    }
    printf(" %d", x + i * size);
  }
  printf("\n");
}

// Function to draw the spiral
void draw_spiral(int x, int y) {
  // Initialize the starting position of the spiral
  int x0 = x;
  int y0 = y;

  // Loop through the squares of the spiral
  for (int i = 0; i < N; i++) {
    // Calculate the next position of the spiral
    int x1 = x0 + R * cos(A + i * S);
    int y1 = y0 + R * sin(A + i * S);

    // Draw the square at the current position
    draw_square(x1, y1, S);

    // Update the starting position of the spiral
    x0 = x1;
    y0 = y1;
  }
}

int main() {
  // Set the starting position of the spiral
  int x = 0;
  int y = 0;

  // Draw the spiral
  draw_spiral(x, y);

  return 0;
}