//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

// Define some bitwise operations
#define SET_BIT(x, bit) ((x) |= (1 << (bit)))
#define UNSET_BIT(x, bit) ((x) &= ~(1 << (bit)))
#define TOGGLE_BIT(x, bit) ((x) ^= (1 << (bit)))
#define GET_BIT(x, bit) (((x) >> (bit)) & 1)

// Define some bitwise constants
#define BIT_0 0
#define BIT_1 1
#define BIT_2 2
#define BIT_3 3
#define BIT_4 4
#define BIT_5 5
#define BIT_6 6
#define BIT_7 7

// Define some bitwise functions
uint8_t set_bit(uint8_t x, uint8_t bit) {
  return SET_BIT(x, bit);
}

uint8_t unset_bit(uint8_t x, uint8_t bit) {
  return UNSET_BIT(x, bit);
}

uint8_t toggle_bit(uint8_t x, uint8_t bit) {
  return TOGGLE_BIT(x, bit);
}

uint8_t get_bit(uint8_t x, uint8_t bit) {
  return GET_BIT(x, bit);
}

// Define a struct to represent a bitfield
typedef struct {
  uint8_t bit0 : 1;
  uint8_t bit1 : 1;
  uint8_t bit2 : 1;
  uint8_t bit3 : 1;
  uint8_t bit4 : 1;
  uint8_t bit5 : 1;
  uint8_t bit6 : 1;
  uint8_t bit7 : 1;
} bitfield_t;

// Define some bitfield operations
#define SET_BITFIELD(x, bit) ((x).bit = 1)
#define UNSET_BITFIELD(x, bit) ((x).bit = 0)
#define TOGGLE_BITFIELD(x, bit) ((x).bit ^= 1)
#define GET_BITFIELD(x, bit) ((x).bit)

// Define a function to print a bitfield
void print_bitfield(bitfield_t x) {
  printf("bitfield: %08b\n", x);
}

// Define a main function
int main() {
  // Create a uint8_t variable
  uint8_t x = 0;

  // Set the 3rd bit of x
  x = set_bit(x, BIT_2);

  // Unset the 5th bit of x
  x = unset_bit(x, BIT_4);

  // Toggle the 7th bit of x
  x = toggle_bit(x, BIT_6);

  // Get the value of the 1st bit of x
  uint8_t bit0 = get_bit(x, BIT_0);

  // Print the value of x
  printf("x: %08b\n", x);

  // Create a bitfield variable
  bitfield_t y;

  // Set the 3rd bit of y
  y.bit2 = 1;

  // Unset the 5th bit of y
  y.bit4 = 0;

  // Toggle the 7th bit of y
  y.bit6 ^= 1;

  // Get the value of the 1st bit of y
  uint8_t bit0_y = y.bit0;

  // Print the value of y
  print_bitfield(y);

  return 0;
}