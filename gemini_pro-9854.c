//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: all-encompassing
#include <stdio.h>

int main() {
  int a = 10, b = 5;

  // Bitwise AND (&)
  printf("Bitwise AND (a & b) = %d\n", a & b); // 0

  // Bitwise OR (|)
  printf("Bitwise OR (a | b) = %d\n", a | b); // 15

  // Bitwise XOR (^)
  printf("Bitwise XOR (a ^ b) = %d\n", a ^ b); // 15

  // Bitwise NOT (~)
  printf("Bitwise NOT (~a) = %d\n", ~a); // -11

  // Shift operators
  // Left shift (<<)
  printf("Left shift (a << 2) = %d\n", a << 2); // 40

  // Right shift (>>)
  printf("Right shift (a >> 2) = %d\n", a >> 2); // 2

  // Bitwise Operators for Bit Manipulation
  // Set a particular bit to 1
  a = a | (1 << 3); // Set the 3rd bit of a to 1
  printf("Set the 3rd bit of a to 1 (a | (1 << 3)) = %d\n", a); // 14

  // Set a particular bit to 0
  a = a & ~(1 << 3); // Clear the 3rd bit of a to 0
  printf("Clear the 3rd bit of a to 0 (a & ~(1 << 3)) = %d\n", a); // 10

  // Check if a particular bit is set
  if (a & (1 << 3)) {
    printf("The 3rd bit of a is set\n"); // True
  } else {
    printf("The 3rd bit of a is not set\n"); // False
  }

  // Bitwise Operators for Calculations
  // Multiply two numbers using bitwise shifts
  printf("Multiply 10 by 3 using bitwise shifts (10 << 1 + 1) = %d\n",
         10 << 1 + 1); // 30

  // Count the number of set bits in a number
  int cnt = 0;
  while (a) {
    cnt += a & 1;
    a >>= 1;
  }
  printf("Number of set bits in 10 (10) = %d\n", cnt); // 2

  // Bitwise Operators in Masking
  // Mask all the lower bits of a number
  a = a & 0xFFFF0000; // Mask all the lower 16 bits of a
  printf("Mask all the lower 16 bits of 10 (10 & 0xFFFF0000) = %d\n", a);

  // Mask all the higher bits of a number
  a = a | 0x0000FFFF; // Mask all the higher 16 bits of a
  printf("Mask all the higher 16 bits of 10 (10 | 0x0000FFFF) = %d\n", a);

  // Bitwise Operators for Data Compression
  // Pack two 8-bit numbers into a single 16-bit number
  unsigned short packed = (a << 8) | b;
  printf("Pack 10 and 5 into a single 16-bit number = %d\n", packed); // 20485

  // Unpack the two 8-bit numbers from the 16-bit number
  a = (packed >> 8) & 0xFF;
  b = packed & 0xFF;
  printf("Unpack 10 and 5 from the 16-bit number = %d and %d\n", a, b);

  return 0;
}