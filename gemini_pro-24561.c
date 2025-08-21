//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

typedef unsigned long long bitmask;

// Define a bitmask for a given bit position
#define BIT(n) (1ULL << (n))

// Create a bitmask with all bits set
#define ALL_ONES 0xFFFFFFFFFFFFFFFF

// Create a bitmask with no bits set
#define ALL_ZEROS 0x0000000000000000

// Check if a bit is set in a bitmask
#define BIT_SET(mask, n) ((mask & BIT(n)) != 0)

// Set a bit in a bitmask
#define BIT_SET_FLAG(mask, n) (mask |= BIT(n))

// Clear a bit in a bitmask
#define BIT_CLEAR_FLAG(mask, n) (mask &= ~BIT(n))

// Toggle a bit in a bitmask
#define BIT_TOGGLE_FLAG(mask, n) (mask ^= BIT(n))

// Count the number of bits set in a bitmask
#define BIT_COUNT(mask) __builtin_popcountll(mask)

// Reverse the bits in a bitmask
#define BIT_REVERSE(mask) __builtin_clzll(mask)

// Rotate the bits in a bitmask left by n positions
#define BIT_ROTATE_LEFT(mask, n) ((mask << n) | (mask >> (64 - n)))

// Rotate the bits in a bitmask right by n positions
#define BIT_ROTATE_RIGHT(mask, n) ((mask >> n) | (mask << (64 - n)))

int main() {
  // Create a bitmask with the value 0xABCDEF0123456789
  bitmask mask = 0xABCDEF0123456789;

  // Print the bitmask in binary
  printf("Original bitmask:\n");
  for (int i = 63; i >= 0; i--) {
    printf("%d", BIT_SET(mask, i) ? 1 : 0);
  }
  puts("");

  // Set the 3rd bit in the bitmask
  BIT_SET_FLAG(mask, 3);

  // Print the bitmask in binary
  printf("Bitmask after setting the 3rd bit:\n");
  for (int i = 63; i >= 0; i--) {
    printf("%d", BIT_SET(mask, i) ? 1 : 0);
  }
  puts("");

  // Clear the 7th bit in the bitmask
  BIT_CLEAR_FLAG(mask, 7);

  // Print the bitmask in binary
  printf("Bitmask after clearing the 7th bit:\n");
  for (int i = 63; i >= 0; i--) {
    printf("%d", BIT_SET(mask, i) ? 1 : 0);
  }
  puts("");

  // Toggle the 11th bit in the bitmask
  BIT_TOGGLE_FLAG(mask, 11);

  // Print the bitmask in binary
  printf("Bitmask after toggling the 11th bit:\n");
  for (int i = 63; i >= 0; i--) {
    printf("%d", BIT_SET(mask, i) ? 1 : 0);
  }
  puts("");

  // Count the number of bits set in the bitmask
  int count = BIT_COUNT(mask);
  printf("Number of bits set in the bitmask: %d\n", count);

  // Reverse the bits in the bitmask
  bitmask reversed = BIT_REVERSE(mask);

  // Print the reversed bitmask in binary
  printf("Reversed bitmask:\n");
  for (int i = 63; i >= 0; i--) {
    printf("%d", BIT_SET(reversed, i) ? 1 : 0);
  }
  puts("");

  // Rotate the bits in the bitmask left by 3 positions
  bitmask rotated_left = BIT_ROTATE_LEFT(mask, 3);

  // Print the rotated bitmask in binary
  printf("Bitmask after rotating left by 3 positions:\n");
  for (int i = 63; i >= 0; i--) {
    printf("%d", BIT_SET(rotated_left, i) ? 1 : 0);
  }
  puts("");

  // Rotate the bits in the bitmask right by 5 positions
  bitmask rotated_right = BIT_ROTATE_RIGHT(mask, 5);

  // Print the rotated bitmask in binary
  printf("Bitmask after rotating right by 5 positions:\n");
  for (int i = 63; i >= 0; i--) {
    printf("%d", BIT_SET(rotated_right, i) ? 1 : 0);
  }
  puts("");

  return 0;
}