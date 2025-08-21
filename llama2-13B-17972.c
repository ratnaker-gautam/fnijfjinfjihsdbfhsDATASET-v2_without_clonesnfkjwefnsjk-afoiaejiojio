//LLAMA2-13B DATASET v1.0 Category: Bitwise operations ; Style: retro
#include <stdio.h>
#include <stdint.h>

#define BITS_PER_BYTE 8
#define BITS_PER_WORD 32

// Utility functions
uint32_t get_bit(uint32_t word, uint8_t bit) {
  return word & (1 << bit);
}

void set_bit(uint32_t *word, uint8_t bit) {
  *word |= (1 << bit);
}

void clear_bit(uint32_t *word, uint8_t bit) {
  *word &= ~(1 << bit);
}

void toggle_bit(uint32_t *word, uint8_t bit) {
  *word ^= (1 << bit);
}

// Main program
int main() {
  uint32_t word = 0x12345678;

  // Bit manipulation examples
  printf("Original word: %08x\n", word);

  // Set a bit
  set_bit(&word, 2);
  printf("Word with set bit: %08x\n", word);

  // Clear a bit
  clear_bit(&word, 3);
  printf("Word with cleared bit: %08x\n", word);

  // Toggle a bit
  toggle_bit(&word, 4);
  printf("Word with toggled bit: %08x\n", word);

  // Check if a bit is set
  if (get_bit(word, 5)) {
    printf("Bit 5 is set\n");
  } else {
    printf("Bit 5 is clear\n");
  }

  // Check if a bit is clear
  if (!get_bit(word, 6)) {
    printf("Bit 6 is clear\n");
  } else {
    printf("Bit 6 is set\n");
  }

  // AND and OR operations
  uint32_t result = word & 0x000000ff;
  printf("Word & 0x000000ff: %08x\n", result);

  result = word | 0x0000ff00;
  printf("Word | 0x0000ff00: %08x\n", result);

  // XOR operation
  result = word ^ 0x00010000;
  printf("Word ^ 0x00010000: %08x\n", result);

  return 0;
}