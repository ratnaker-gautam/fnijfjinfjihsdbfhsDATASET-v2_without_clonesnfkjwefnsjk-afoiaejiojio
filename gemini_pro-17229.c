//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: dynamic
#include <stdio.h>

int main() {
  int a = 0b1010;
  int b = 0b1100;

  // Bitwise AND
  int c = a & b;
  printf("Bitwise AND: %d\n", c); // Output: 0b1000

  // Bitwise OR
  int d = a | b;
  printf("Bitwise OR: %d\n", d); // Output: 0b1110

  // Bitwise XOR
  int e = a ^ b;
  printf("Bitwise XOR: %d\n", e); // Output: 0b0110

  // Bitwise NOT
  int f = ~a;
  printf("Bitwise NOT: %d\n", f); // Output: 0b0101

  // Bitwise left shift
  int g = a << 1;
  printf("Bitwise left shift: %d\n", g); // Output: 0b10100

  // Bitwise right shift
  int h = a >> 1;
  printf("Bitwise right shift: %d\n", h); // Output: 0b0101

  // Bitwise rotate left
  int i = (a << 2) | (a >> 4);
  printf("Bitwise rotate left: %d\n", i); // Output: 0b1001

  // Bitwise rotate right
  int j = (a >> 2) | (a << 4);
  printf("Bitwise rotate right: %d\n", j); // Output: 0b1100

  // Bitwise conditional
  int k = (a == b) ? 1 : 0;
  printf("Bitwise conditional: %d\n", k); // Output: 0

  // Bitwise clear bit
  int l = a & ~(1 << 2);
  printf("Bitwise clear bit: %d\n", l); // Output: 0b1000

  // Bitwise set bit
  int m = a | (1 << 2);
  printf("Bitwise set bit: %d\n", m); // Output: 0b1110

  // Bitwise toggle bit
  int n = a ^ (1 << 2);
  printf("Bitwise toggle bit: %d\n", n); // Output: 0b1110

  return 0;
}