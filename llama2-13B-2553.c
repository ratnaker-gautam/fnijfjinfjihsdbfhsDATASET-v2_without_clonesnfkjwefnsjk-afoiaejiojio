//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: detailed
#include <stdio.h>

// Function to draw a single hexagon
void draw_hexagon(int x, int y) {
  // Draw a line to the left
  printf("   /_/\n");
  // Draw a line to the top
  printf("  /_/\\\n");
  // Draw a line to the right
  printf(" /_/ \\");
  // Draw a line to the bottom
  printf(" \\_/");
  // Draw a line to the left
  printf("   /_/");
}

// Function to draw the entire pattern
void draw_pattern(int size) {
  int i, j;

  // Set the starting position of the pattern
  int x = 10;
  int y = 10;

  // Set the size of the pattern
  int hex_size = 5;

  // Loop for the rows
  for (i = 0; i < size; i++) {
    // Loop for the columns
    for (j = 0; j < size; j++) {
      // Draw a hexagon at the current position
      draw_hexagon(x, y);

      // Increment the x position for the next hexagon
      x += hex_size;

      // If the x position exceeds the edge of the pattern, reset it
      if (x > size * hex_size) {
        x = 10;
        y += hex_size;
      }
    }

    // If the y position exceeds the edge of the pattern, reset it
    if (y > size * hex_size) {
      y = 10;
      x = 10;
    }
  }
}

int main() {
  // Call the draw_pattern function with a size of 10
  draw_pattern(10);

  return 0;
}