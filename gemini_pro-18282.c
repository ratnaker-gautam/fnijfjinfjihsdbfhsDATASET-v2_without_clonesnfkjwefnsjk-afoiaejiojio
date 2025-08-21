//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

int main() {
  // Initialize variables
  int a = 5, b = 3;

  // Bitwise AND operation
  int and = a & b;
  printf("Bitwise AND of %d and %d is: %d\n", a, b, and);

  // Bitwise OR operation
  int or = a | b;
  printf("Bitwise OR of %d and %d is: %d\n", a, b, or);

  // Bitwise XOR operation
  int xor = a ^ b;
  printf("Bitwise XOR of %d and %d is: %d\n", a, b, xor);

  // Bitwise NOT operation
  int not = ~a;
  printf("Bitwise NOT of %d is: %d\n", a, not);

  // Bitwise left shift operation
  int lshift = a << 2;
  printf("Bitwise left shift of %d by 2 is: %d\n", a, lshift);

  // Bitwise right shift operation
  int rshift = a >> 2;
  printf("Bitwise right shift of %d by 2 is: %d\n", a, rshift);

  // Bitwise complement operation
  int comp = a ^ (-1);
  printf("Bitwise complement of %d is: %d\n", a, comp);

  // Bitwise extract operation
  int extract = a & (1 << 2);
  printf("Bitwise extract of the 3rd bit of %d is: %d\n", a, extract);

  // Bitwise insert operation
  int insert = a | (1 << 2);
  printf("Bitwise insert of 1 into the 3rd bit of %d is: %d\n", a, insert);

  // Bitwise clear operation
  int clear = a & ~(1 << 2);
  printf("Bitwise clear of the 3rd bit of %d is: %d\n", a, clear);

  // Bitwise toggle operation
  int toggle = a ^ (1 << 2);
  printf("Bitwise toggle of the 3rd bit of %d is: %d\n", a, toggle);

  return 0;
}