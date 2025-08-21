//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: high level of detail
#include <stdio.h>

int main() {
  int a = 5; // 0101
  int b = 3; // 0011
  int c;

  // Bitwise AND
  c = a & b; // 0001 => 1
  printf("Bitwise AND (a & b): %d\n", c);

  // Bitwise OR
  c = a | b; // 0111 => 7
  printf("Bitwise OR (a | b): %d\n", c);

  // Bitwise XOR
  c = a ^ b; // 0110 => 6
  printf("Bitwise XOR (a ^ b): %d\n", c);

  // Bitwise NOT
  c = ~a; // 1010 => -6
  printf("Bitwise NOT (~a): %d\n", c);

  // Bitwise left shift
  c = a << 2; // 0101 << 2 => 10100 => 20
  printf("Bitwise left shift (a << 2): %d\n", c);

  // Bitwise right shift
  c = a >> 2; // 0101 >> 2 => 0001 => 1
  printf("Bitwise right shift (a >> 2): %d\n", c);

  // Bitwise AND with a mask
  int mask = 0x0F; // Binary mask: 00001111
  c = a & mask; // 0101 & 00001111 => 00000101 => 5
  printf("Bitwise AND with a mask (a & mask): %d\n", c);

  // Bitwise OR with a mask
  mask = 0xF0; // Binary mask: 11110000
  c = a | mask; // 0101 | 11110000 => 11110101 => 253
  printf("Bitwise OR with a mask (a | mask): %d\n", c);

  // Bitwise XOR with a mask
  mask = 0xAA; // Binary mask: 10101010
  c = a ^ mask; // 0101 ^ 10101010 => 11101111 => 239
  printf("Bitwise XOR with a mask (a ^ mask): %d\n", c);

  // Bitwise NOT with a mask
  mask = 0xFF; // Binary mask: 11111111
  c = ~a & mask; // ~(0101) & 11111111 => 10101010 => 170
  printf("Bitwise NOT with a mask (~a & mask): %d\n", c);

  // Bitwise AND with a bit position
  int bit_position = 2;
  c = a & (1 << bit_position); // 0101 & (00000100) => 00000100 => 4
  printf("Bitwise AND with a bit position (a & (1 << bit_position)): %d\n", c);

  // Bitwise OR with a bit position
  bit_position = 3;
  c = a | (1 << bit_position); // 0101 | (00001000) => 00001101 => 13
  printf("Bitwise OR with a bit position (a | (1 << bit_position)): %d\n", c);

  // Bitwise XOR with a bit position
  bit_position = 1;
  c = a ^ (1 << bit_position); // 0101 ^ (00000010) => 01010011 => 83
  printf("Bitwise XOR with a bit position (a ^ (1 << bit_position)): %d\n", c);

  return 0;
}