//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: scientific
#include <stdio.h>
#include <stdint.h>

int main() {
  uint8_t byte1 = 0b11001010; // binary number
  uint8_t byte2 = 0b00110101;
  uint8_t result;

  // Bitwise AND operation
  result = byte1 & byte2;
  printf("Bitwise AND operation: %d\n", result);

  // Bitwise OR operation
  result = byte1 | byte2;
  printf("Bitwise OR operation: %d\n", result);

  // Bitwise XOR operation
  result = byte1 ^ byte2;
  printf("Bitwise XOR operation: %d\n", result);

  // Bitwise NOT operation
  result = ~byte1;
  printf("Bitwise NOT operation: %d\n", result);

  // Left Shift operation
  result = byte1 << 2;
  printf("Left Shift operation: %d\n", result);

  // Right Shift operation
  result = byte1 >> 2;
  printf("Right Shift operation: %d\n", result);

  // Bitwise AND with a mask operation
  uint8_t mask = 0b11110000;
  result = byte1 & mask;
  printf("Bitwise AND with a mask operation: %d\n", result);

  // Bitwise OR with a mask operation
  result = byte1 | mask;
  printf("Bitwise OR with a mask operation: %d\n", result);

  // Bitwise XOR with a mask operation
  result = byte1 ^ mask;
  printf("Bitwise XOR with a mask operation: %d\n", result);

  // Bitwise NOT with a mask operation
  result = ~(byte1 & mask);
  printf("Bitwise NOT with a mask operation: %d\n", result);

  return 0;
}