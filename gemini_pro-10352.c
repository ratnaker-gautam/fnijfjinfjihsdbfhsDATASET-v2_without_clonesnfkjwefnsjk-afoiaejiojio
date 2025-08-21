//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: single-threaded
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

// Function to perform bitwise AND operation on two numbers
uint64_t bitwise_and(uint64_t a, uint64_t b) {
  return a & b;
}

// Function to perform bitwise OR operation on two numbers
uint64_t bitwise_or(uint64_t a, uint64_t b) {
  return a | b;
}

// Function to perform bitwise XOR operation on two numbers
uint64_t bitwise_xor(uint64_t a, uint64_t b) {
  return a ^ b;
}

// Function to perform bitwise NOT operation on a number
uint64_t bitwise_not(uint64_t a) {
  return ~a;
}

// Function to perform bitwise left shift operation on a number
uint64_t bitwise_left_shift(uint64_t a, uint8_t n) {
  return a << n;
}

// Function to perform bitwise right shift operation on a number
uint64_t bitwise_right_shift(uint64_t a, uint8_t n) {
  return a >> n;
}

// Function to check if a number is a power of 2
int is_power_of_2(uint64_t n) {
  return (n & (n - 1)) == 0;
}

// Function to find the highest bit position of a number
int highest_bit_position(uint64_t n) {
  int position = 0;
  while (n >>= 1) {
    position++;
  }
  return position;
}

// Function to find the lowest bit position of a number
int lowest_bit_position(uint64_t n) {
  int position = 0;
  while (!(n & 1)) {
    n >>= 1;
    position++;
  }
  return position;
}

// Function to count the number of bits set in a number
int count_bits_set(uint64_t n) {
  int count = 0;
  while (n) {
    count += n & 1;
    n >>= 1;
  }
  return count;
}

// Function to reverse the bits of a number
uint64_t reverse_bits(uint64_t n) {
  uint64_t reversed_bits = 0;
  for (int i = 0; i < 64; i++) {
    reversed_bits |= ((n >> i) & 1) << (63 - i);
  }
  return reversed_bits;
}

int main() {
  // Perform bitwise AND operation
  uint64_t a = 0b10101010101010101010101010101010;
  uint64_t b = 0b01010101010101010101010101010101;
  uint64_t result_and = bitwise_and(a, b);
  printf("Bitwise AND result: %llu\n", result_and);

  // Perform bitwise OR operation
  uint64_t result_or = bitwise_or(a, b);
  printf("Bitwise OR result: %llu\n", result_or);

  // Perform bitwise XOR operation
  uint64_t result_xor = bitwise_xor(a, b);
  printf("Bitwise XOR result: %llu\n", result_xor);

  // Perform bitwise NOT operation
  uint64_t result_not = bitwise_not(a);
  printf("Bitwise NOT result: %llu\n", result_not);

  // Perform bitwise left shift operation
  uint64_t result_left_shift = bitwise_left_shift(a, 2);
  printf("Bitwise left shift result: %llu\n", result_left_shift);

  // Perform bitwise right shift operation
  uint64_t result_right_shift = bitwise_right_shift(a, 2);
  printf("Bitwise right shift result: %llu\n", result_right_shift);

  // Check if a number is a power of 2
  int is_power_2 = is_power_of_2(a);
  printf("Is %llu a power of 2? %s\n", a, is_power_2 ? "Yes" : "No");

  // Find the highest bit position of a number
  int highest_bit = highest_bit_position(a);
  printf("Highest bit position of %llu: %d\n", a, highest_bit);

  // Find the lowest bit position of a number
  int lowest_bit = lowest_bit_position(a);
  printf("Lowest bit position of %llu: %d\n", a, lowest_bit);

  // Count the number of bits set in a number
  int bits_set = count_bits_set(a);
  printf("Number of bits set in %llu: %d\n", a, bits_set);

  // Reverse the bits of a number
  uint64_t reversed_bits = reverse_bits(a);
  printf("Reversed bits of %llu: %llu\n", a, reversed_bits);

  return 0;
}