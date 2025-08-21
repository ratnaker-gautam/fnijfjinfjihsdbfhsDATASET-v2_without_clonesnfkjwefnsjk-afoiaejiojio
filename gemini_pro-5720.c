//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>

int main() {
  // Define the shape
  int shape = 0b11111111;

  // Shift the shape to the right
  shape >>= 1;

  // Print the shape
  printf("%d\n", shape);

  // Shift the shape to the left
  shape <<= 1;

  // Print the shape
  printf("%d\n", shape);

  // Rotate the shape to the right
  shape = (shape >> 1) | (shape << 7);

  // Print the shape
  printf("%d\n", shape);

  // Rotate the shape to the left
  shape = (shape << 1) | (shape >> 7);

  // Print the shape
  printf("%d\n", shape);

  // Invert the shape
  shape = ~shape;

  // Print the shape
  printf("%d\n", shape);

  // Set the least significant bit
  shape |= 1;

  // Print the shape
  printf("%d\n", shape);

  // Clear the least significant bit
  shape &= ~1;

  // Print the shape
  printf("%d\n", shape);

  // Toggle the least significant bit
  shape ^= 1;

  // Print the shape
  printf("%d\n", shape);

  // Get the number of set bits
  int count = 0;
  while (shape) {
    count += shape & 1;
    shape >>= 1;
  }

  // Print the number of set bits
  printf("%d\n", count);

  return 0;
}