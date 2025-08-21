//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: creative
#include <stdio.h>
#include <stdlib.h>

// Custom data type for bit operations
typedef unsigned char Bitfield;

// Function to set a bit at a specific position
Bitfield set_bit(Bitfield field, unsigned char position) {
  return field | (1 << position);
}

// Function to clear a bit at a specific position
Bitfield clear_bit(Bitfield field, unsigned char position) {
  return field & ~(1 << position);
}

// Function to toggle a bit at a specific position
Bitfield toggle_bit(Bitfield field, unsigned char position) {
  return field ^ (1 << position);
}

// Function to check if a bit is set at a specific position
int is_bit_set(Bitfield field, unsigned char position) {
  return (field & (1 << position)) != 0;
}

// Function to print a bitfield as a binary string
void print_bitfield(Bitfield field) {
  for (int i = 7; i >= 0; i--) {
    printf("%d", (field >> i) & 1);
  }
  printf("\n");
}

int main() {
  // Initialize a bitfield
  Bitfield field = 0b00000000;

  // Set the 3rd bit
  field = set_bit(field, 2);
  printf("Bitfield after setting the 3rd bit: ");
  print_bitfield(field);

  // Clear the 5th bit
  field = clear_bit(field, 4);
  printf("Bitfield after clearing the 5th bit: ");
  print_bitfield(field);

  // Toggle the 7th bit
  field = toggle_bit(field, 6);
  printf("Bitfield after toggling the 7th bit: ");
  print_bitfield(field);

  // Check if the 2nd bit is set
  printf("Is the 2nd bit set? %d\n", is_bit_set(field, 1));

  return 0;
}