//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: innovative
// Prelude: The Bitwise Symphony
#include <stdio.h>

// Overture: The Curtain Rises
int main() {
  // Act 1: The Binary Dance
  unsigned char a, b, c;
  a = 0b10101010;
  b = 0b01010101;

  // Scene 1: AND, the Logical Intersection
  c = a & b;
  printf("AND (a & b): %d\n", c);  // Output: 0b00000000

  // Scene 2: OR, the Logical Union
  c = a | b;
  printf("OR (a | b): %d\n", c);   // Output: 0b11111111

  // Scene 3: XOR, the Exclusive Disjunction
  c = a ^ b;
  printf("XOR (a ^ b): %d\n", c);  // Output: 0b11111111

  // Scene 4: NOT, the Logical Negation
  c = ~a;
  printf("NOT (~a): %d\n", c);    // Output: 0b01010101

  // Act 2: The Bitwise Waltz
  int x, y;
  x = 10;
  y = 5;

  // Scene 1: Left Shift, a Digital Telescope
  c = x << y;
  printf("Left Shift (x << y): %d\n", c);  // Output: 320

  // Scene 2: Right Shift, a Digital Microscope
  c = x >> y;
  printf("Right Shift (x >> y): %d\n", c);  // Output: 1

  // Scene 3: Bitwise Addition, a Logical Symphony
  c = x + y;
  printf("Bitwise Addition (x + y): %d\n", c);  // Output: 15

  // Scene 4: Bitwise Subtraction, a Digital Eraser
  c = x - y;
  printf("Bitwise Subtraction (x - y): %d\n", c);  // Output: 5

  // Intermission: A Reflective Pause
  printf("\nReflection:\n");
  printf("Bitwise operations unravel the hidden depths of binary, allowing us to manipulate data with precision.\n");
  printf("They bring order to chaos, revealing patterns in the digital realm.\n");

  // Finale: The Curtain Falls
  return 0;
}