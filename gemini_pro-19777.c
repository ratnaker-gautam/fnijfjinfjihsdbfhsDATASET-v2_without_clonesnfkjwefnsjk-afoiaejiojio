//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: irregular
#include <stdio.h>

int main() {
  // Define two integers
  int a = 15, b = 27;

  // Bitwise AND (&)
  // The bitwise AND operator (&) performs a logical AND operation on each pair of bits in the two operands.
  int andResult = a & b;
  printf("Bitwise AND (a & b) = %d\n", andResult);

  // Bitwise OR (|)
  // The bitwise OR operator (|) performs a logical OR operation on each pair of bits in the two operands.
  int orResult = a | b;
  printf("Bitwise OR (a | b) = %d\n", orResult);

  // Bitwise XOR (^)
  // The bitwise XOR operator (^) performs a logical XOR operation on each pair of bits in the two operands.
  int xorResult = a ^ b;
  printf("Bitwise XOR (a ^ b) = %d\n", xorResult);

  // Bitwise NOT (~)
  // The bitwise NOT operator (~) performs a logical NOT operation on each bit in the operand.
  int notResult = ~a;
  printf("Bitwise NOT (~a) = %d\n", notResult);

  // Bitwise left shift (<<)
  // The bitwise left shift operator (<<) shifts the bits in the operand to the left by the specified number of positions.
  int leftShiftResult = a << 2;
  printf("Bitwise left shift (a << 2) = %d\n", leftShiftResult);

  // Bitwise right shift (>>)
  // The bitwise right shift operator (>>) shifts the bits in the operand to the right by the specified number of positions.
  int rightShiftResult = a >> 2;
  printf("Bitwise right shift (a >> 2) = %d\n", rightShiftResult);

  // Create a bitmask
  int bitmask = 0b11111111;

  // Apply the bitmask to an integer
  int maskedResult = a & bitmask;
  printf("Bitmask (a & bitmask) = %d\n", maskedResult);

  // Check if a bit is set
  int bitPosition = 3;
  int bitIsSet = (a & (1 << bitPosition)) != 0;
  printf("Bit %d is set? %s\n", bitPosition, bitIsSet ? "Yes" : "No");

  // Set a bit
  a |= (1 << bitPosition);
  printf("Bit %d set (a |= (1 << bitPosition)) = %d\n", bitPosition, a);

  // Clear a bit
  a &= ~(1 << bitPosition);
  printf("Bit %d cleared (a &= ~(1 << bitPosition)) = %d\n", bitPosition, a);

  // Toggle a bit
  a ^= (1 << bitPosition);
  printf("Bit %d toggled (a ^= (1 << bitPosition)) = %d\n", bitPosition, a);

  return 0;
}