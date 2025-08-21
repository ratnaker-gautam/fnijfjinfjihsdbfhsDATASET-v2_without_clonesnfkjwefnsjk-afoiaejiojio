//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

int main() {
  // Initialize two unsigned int variables
  unsigned int a = 0xABCD;
  unsigned int b = 0xEF01;

  // Perform bitwise AND operation (&)
  unsigned int andResult = a & b;

  // Perform bitwise OR operation (|)
  unsigned int orResult = a | b;

  // Perform bitwise XOR operation (^)
  unsigned int xorResult = a ^ b;

  // Perform bitwise NOT operation (~) on a
  unsigned int notResult = ~a;

  // Perform bitwise left shift operation (<<) by 2 bits
  unsigned int leftShiftResult = a << 2;

  // Perform bitwise right shift operation (>>) by 2 bits
  unsigned int rightShiftResult = a >> 2;

  // Print the results
  printf("AND Result: %x\n", andResult);
  printf("OR Result: %x\n", orResult);
  printf("XOR Result: %x\n", xorResult);
  printf("NOT Result: %x\n", notResult);
  printf("Left Shift Result: %x\n", leftShiftResult);
  printf("Right Shift Result: %x\n", rightShiftResult);

  // Perform bitwise field extraction operation
  // Extract bits 4 to 7 from a using the mask 0xF0
  unsigned int fieldExtractionResult = (a & 0xF0) >> 4;

  // Print the result
  printf("Field Extraction Result: %x\n", fieldExtractionResult);

  // Perform bitwise field insertion operation
  // Insert the bits 0x0F into a at bit position 4 using the mask 0xF0
  unsigned int fieldInsertionResult = (a & ~0xF0) | (0x0F << 4);

  // Print the result
  printf("Field Insertion Result: %x\n", fieldInsertionResult);

  return 0;
}