//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: shape shifting
// A Bitwise Odyssey: Shape Shifting in C

#include <stdio.h>
#include <stdlib.h>

// Define the initial shape
#define SHAPE_INIT 0b1111

// Define the shape transformation operations
#define SHIFT_LEFT(n) n << 1
#define SHIFT_RIGHT(n) n >> 1
#define ROTATE_LEFT(n) (n << 1) | (n >> (sizeof(unsigned) * 8 - 1))
#define ROTATE_RIGHT(n) (n >> 1) | (n << (sizeof(unsigned) * 8 - 1))
#define INVERT(n) ~n

// Define the shape display function
#define DISPLAY_SHAPE(shape) printf("%04b\n", shape)

// Embark on the bitwise transformation journey
int main() {
  unsigned shape = SHAPE_INIT;

  // Shape shifting loop
  for (int i = 0; i < 10; i++) {
    // Select a random operation
    int operation = rand() % 4;

    // Perform the operation on the shape
    switch (operation) {
      case 0:
        shape = SHIFT_LEFT(shape);
        break;
      case 1:
        shape = SHIFT_RIGHT(shape);
        break;
      case 2:
        shape = ROTATE_LEFT(shape);
        break;
      case 3:
        shape = ROTATE_RIGHT(shape);
        break;
    }

    // Invert the shape occasionally
    if (rand() % 5 == 0) {
      shape = INVERT(shape);
    }

    // Display the transformed shape
    DISPLAY_SHAPE(shape);
  }

  return 0;
}