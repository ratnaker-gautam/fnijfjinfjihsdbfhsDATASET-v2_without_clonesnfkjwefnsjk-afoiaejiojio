//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

int main() {
  // Declare and initialize variables
  int a = 0b10101110;
  int b = 0b01001111;
  int c;

  // Perform bitwise operations
  c = a & b;  // Bitwise AND
  printf("Bitwise AND: %d\n", c);
  c = a | b;  // Bitwise OR
  printf("Bitwise OR: %d\n", c);
  c = a ^ b;  // Bitwise XOR
  printf("Bitwise XOR: %d\n", c);
  c = ~a;  // Bitwise NOT
  printf("Bitwise NOT: %d\n", c);
  c = a << 2;  // Bitwise left shift
  printf("Bitwise left shift: %d\n", c);
  c = a >> 2;  // Bitwise right shift
  printf("Bitwise right shift: %d\n", c);

  // Check if a bit is set
  if (a & (1 << 5)) {
    printf("Bit 5 is set in a\n");
  } else {
    printf("Bit 5 is not set in a\n");
  }

  // Set a bit
  a = a | (1 << 5);
  printf("Bit 5 is now set in a: %d\n", a);

  // Clear a bit
  a = a & ~(1 << 5);
  printf("Bit 5 is now cleared in a: %d\n", a);

  // Toggle a bit
  a = a ^ (1 << 5);
  printf("Bit 5 is now toggled in a: %d\n", a);

  // Get the number of set bits in a number
  int count = 0;
  while (a) {
    count += a & 1;
    a >>= 1;
  }
  printf("Number of set bits in a: %d\n", count);

  // Reverse the bits in a number
  int reversed = 0;
  while (a) {
    reversed <<= 1;
    reversed |= a & 1;
    a >>= 1;
  }
  printf("Reversed bits in a: %d\n", reversed);

  return 0;
}