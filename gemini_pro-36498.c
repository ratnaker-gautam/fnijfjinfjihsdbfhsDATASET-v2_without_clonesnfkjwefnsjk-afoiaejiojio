//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int main() {
  // Initialize variables
  uint8_t a = 0b10101010;
  uint8_t b = 0b01010101;
  uint8_t c;

  // Bitwise AND
  c = a & b;
  printf("a & b = %08b\n", c);

  // Bitwise OR
  c = a | b;
  printf("a | b = %08b\n", c);

  // Bitwise XOR
  c = a ^ b;
  printf("a ^ b = %08b\n", c);

  // Bitwise NOT
  c = ~a;
  printf("~a = %08b\n", c);

  // Bitwise shift left
  c = a << 1;
  printf("a << 1 = %08b\n", c);

  // Bitwise shift right
  c = a >> 1;
  printf("a >> 1 = %08b\n", c);

  // Bitwise rotate left
  c = (a << 1) | (a >> 7);
  printf("Rotate(a, 1) = %08b\n", c);

  // Bitwise rotate right
  c = (a >> 1) | (a << 7);
  printf("Rotate(a, -1) = %08b\n", c);

  // Bitwise clear bits
  c = a & ~(1 << 3);
  printf("a & ~(1 << 3) = %08b\n", c);

  // Bitwise set bits
  c = a | (1 << 3);
  printf("a | (1 << 3) = %08b\n", c);

  // Bitwise toggle bits
  c = a ^ (1 << 3);
  printf("a ^ (1 << 3) = %08b\n", c);

  return 0;
}