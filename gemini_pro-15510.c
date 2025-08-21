//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: Ada Lovelace
#include <stdio.h>

// Define the bitwise operators
#define AND &
#define OR |
#define XOR ^
#define NOT ~
#define LSHIFT <<
#define RSHIFT >>

// Define the bitmask
#define BITMASK 0x01

// Define the bit positions
enum {
  BIT_0 = 0,
  BIT_1,
  BIT_2,
  BIT_3,
  BIT_4,
  BIT_5,
  BIT_6,
  BIT_7
};

// Define the bitwise operations
int bitwise_and(int a, int b) {
  return a AND b;
}

int bitwise_or(int a, int b) {
  return a OR b;
}

int bitwise_xor(int a, int b) {
  return a XOR b;
}

int bitwise_not(int a) {
  return NOT a;
}

int bitwise_lshift(int a, int b) {
  return a LSHIFT b;
}

int bitwise_rshift(int a, int b) {
  return a RSHIFT b;
}

// Define the bitmask operations
int bitmask_set(int a, int bit) {
  return a | (BITMASK << bit);
}

int bitmask_clear(int a, int bit) {
  return a & ~(BITMASK << bit);
}

int bitmask_toggle(int a, int bit) {
  return a ^ (BITMASK << bit);
}

int bitmask_check(int a, int bit) {
  return (a & (BITMASK << bit)) != 0;
}

// Print the bitwise operations
void print_bitwise_operations(int a, int b) {
  printf("a = %d (0x%08x)\n", a, a);
  printf("b = %d (0x%08x)\n", b, b);
  printf("a AND b = %d (0x%08x)\n", bitwise_and(a, b), bitwise_and(a, b));
  printf("a OR b = %d (0x%08x)\n", bitwise_or(a, b), bitwise_or(a, b));
  printf("a XOR b = %d (0x%08x)\n", bitwise_xor(a, b), bitwise_xor(a, b));
  printf("NOT a = %d (0x%08x)\n", bitwise_not(a), bitwise_not(a));
  printf("a LSHIFT b = %d (0x%08x)\n", bitwise_lshift(a, b), bitwise_lshift(a, b));
  printf("a RSHIFT b = %d (0x%08x)\n", bitwise_rshift(a, b), bitwise_rshift(a, b));
}

// Print the bitmask operations
void print_bitmask_operations(int a, int bit) {
  printf("a = %d (0x%08x)\n", a, a);
  printf("bit = %d\n", bit);
  printf("a | (BITMASK << bit) = %d (0x%08x)\n", bitmask_set(a, bit), bitmask_set(a, bit));
  printf("a & ~(BITMASK << bit) = %d (0x%08x)\n", bitmask_clear(a, bit), bitmask_clear(a, bit));
  printf("a ^ (BITMASK << bit) = %d (0x%08x)\n", bitmask_toggle(a, bit), bitmask_toggle(a, bit));
  printf("(a & (BITMASK << bit)) != 0 = %d\n", bitmask_check(a, bit), bitmask_check(a, bit));
}

int main() {
  // Print the bitwise operations
  print_bitwise_operations(0x1234, 0x5678);

  // Print the bitmask operations
  print_bitmask_operations(0x1234, BIT_2);

  return 0;
}