//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of prime numbers to generate.
#define MAX_PRIMES 10000

// Define the maximum number of bits to use in the bitset.
#define MAX_BITS (MAX_PRIMES / 8 + 1)

// Create a bitset to store the prime numbers.
unsigned char bitset[MAX_BITS];

// Initialize the bitset to all ones.
void init_bitset() {
  for (int i = 0; i < MAX_BITS; i++) {
    bitset[i] = 0xFF;
  }
}

// Set the bit corresponding to the given prime number to zero.
void set_bit(int prime) {
  int byte_index = prime / 8;
  int bit_index = prime % 8;
  bitset[byte_index] &= ~(1 << bit_index);
}

// Check if the bit corresponding to the given number is set.
int get_bit(int number) {
  int byte_index = number / 8;
  int bit_index = number % 8;
  return (bitset[byte_index] & (1 << bit_index)) != 0;
}

// Generate the prime numbers up to the given maximum.
void generate_primes() {
  // Initialize the bitset.
  init_bitset();

  // Iterate over all numbers from 2 to the maximum.
  for (int i = 2; i <= MAX_PRIMES; i++) {
    // If the bit corresponding to the number is set, then it is a prime number.
    if (get_bit(i)) {
      // Print the prime number.
      printf("%d ", i);

      // Set all multiples of the prime number to zero in the bitset.
      for (int j = i * i; j <= MAX_PRIMES; j += i) {
        set_bit(j);
      }
    }
  }
}

int main() {
  // Generate the prime numbers.
  generate_primes();

  // Print a newline.
  printf("\n");

  return 0;
}