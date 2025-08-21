//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: creative
#include <stdio.h>

int main() {
  int a = 0b10101010;
  int b = 0b01010101;
  int c;

  // Logical AND
  c = a & b;
  printf("Logical AND: %d\n", c);

  // Logical OR
  c = a | b;
  printf("Logical OR: %d\n", c);

  // Logical XOR
  c = a ^ b;
  printf("Logical XOR: %d\n", c);

  // Left shift
  c = a << 2;
  printf("Left shift: %d\n", c);

  // Right shift
  c = a >> 2;
  printf("Right shift: %d\n", c);

  // Bitwise NOT (logical inversion)
  c = ~a;
  printf("Bitwise NOT: %d\n", c);

  // Bitwise complement (1's complement)
  c = -a;
  printf("Bitwise complement: %d\n", c);

  // Bitwise mask
  c = a & 0b11110000;
  printf("Bitwise mask: %d\n", c);

  // Bitwise extract
  c = (a >> 4) & 0b1111;
  printf("Bitwise extract: %d\n", c);

  // Bitwise replace
  c = (a & ~0b1111) | (b & 0b1111);
  printf("Bitwise replace: %d\n", c);

  // Bitwise rotate left
  c = (a << 2) | (a >> 6);
  printf("Bitwise rotate left: %d\n", c);

  // Bitwise rotate right
  c = (a >> 2) | (a << 6);
  printf("Bitwise rotate right: %d\n", c);

  return 0;
}