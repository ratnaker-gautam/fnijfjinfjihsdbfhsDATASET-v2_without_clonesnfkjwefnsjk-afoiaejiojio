//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: invasive
#include <stdio.h>
#define PRINT_BYTE(b) printf("%c%9d\n", (char)b, b)
#define PRINT_HEX(h) printf("%02X\n", h)

int main() {
  unsigned char a = 0xAB;
  unsigned char b = 0x56;

  printf("a: 0x%02X\n", a);
  printf("b: 0x%02X\n", b);

  // Bitwise AND
  unsigned char c = a & b;
  printf("\na & b (bitwise AND): 0x%02X\n", c);
  for (int i = 0; i < 8; i++) PRINT_BYTE((c >> i) & 0x01);

  // Bitwise OR
  c = a | b;
  printf("\na | b (bitwise OR): 0x%02X\n", c);
  for (int i = 0; i < 8; i++) PRINT_BYTE((c >> i) & 0x01);

  // Bitwise XOR
  c = a ^ b;
  printf("\na ^ b (bitwise XOR): 0x%02X\n", c);
  for (int i = 0; i < 8; i++) PRINT_BYTE((c >> i) & 0x01);

  // Bitwise NOT
  c = ~a;
  printf("\n~a (bitwise NOT): 0x%02X\n", c);
  for (int i = 0; i < 8; i++) PRINT_BYTE((c >> i) & 0x01);

  // Bitwise Shift Left
  c = a << 2;
  printf("\na << 2 (bitwise shift left): 0x%02X\n", c);
  for (int i = 0; i < 8; i++) PRINT_BYTE((c >> i) & 0x01);

  // Bitwise Shift Right
  c = a >> 2;
  printf("\na >> 2 (bitwise shift right): 0x%02X\n", c);
  for (int i = 0; i < 8; i++) PRINT_BYTE((c >> i) & 0x01);

  // Mask bits with a bitset
  unsigned char mask = 0x07;
  c = a & mask;
  printf("\na & 0x07 (mask bits with a bitset): 0x%02X\n", c);
  for (int i = 0; i < 8; i++) PRINT_BYTE((c >> i) & 0x01);

  // Set bits with a bitset
  mask = 0x03;
  c = a | mask;
  printf("\na | 0x03 (set bits with a bitset): 0x%02X\n", c);
  for (int i = 0; i < 8; i++) PRINT_BYTE((c >> i) & 0x01);

  // Toggle bits with a bitset
  mask = 0x05;
  c = a ^ mask;
  printf("\na ^ 0x05 (toggle bits with a bitset): 0x%02X\n", c);
  for (int i = 0; i < 8; i++) PRINT_BYTE((c >> i) & 0x01);

  // Increment a number using bitwise operations
  c = a++;
  printf("\na++ (increment a number using bitwise operations): 0x%02X\n", c);
  PRINT_HEX(a);

  // Decrement a number using bitwise operations
  c = a--;
  printf("\na-- (decrement a number using bitwise operations): 0x%02X\n", c);
  PRINT_HEX(a);

  return 0;
}