//LLAMA2-13B DATASET v1.0 Category: Geometric algorithms ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the size of the square grid
const int SIZE = 10;

// Define the spiral angle step
const double STEP = 30;

// Define the color for the spiral
#define COLOR_SPIRAL 0xFF0000

// Define the color for the background
#define COLOR_BACKGROUND 0xFFFFFF

// Function to draw a single square
void draw_square(int x, int y) {
  // Calculate the color for the square based on its position in the spiral
  int color = COLOR_SPIRAL;
  if (x % 2 == 0) {
    color = COLOR_BACKGROUND;
  }

  // Draw the square
  printf(".\33[40m%c", color & 0x0F ? ' ' : 'O');
  printf(" %d %d ", x, y);
}

// Function to draw the spiral of squares
void draw_spiral(int x, int y) {
  // Start at the top-left corner of the grid
  int start_x = 0;
  int start_y = 0;

  // Calculate the angle for each square in the spiral
  double angle = 0;
  for (int i = 0; i < SIZE; i++) {
    for (int j = 0; j < SIZE; j++) {
      // Calculate the x and y coordinates for the current square
      int x = start_x + j * cos(angle) - i * sin(angle);
      int y = start_y + i * cos(angle) + j * sin(angle);

      // Draw the square
      draw_square(x, y);

      // Increment the angle for the next square
      angle += STEP;
    }
  }
}

int main() {
  // Initialize the grid size
  printf("Grid size: %dx%d\n", SIZE, SIZE);

  // Draw the spiral of squares
  draw_spiral(0, 0);

  return 0;
}