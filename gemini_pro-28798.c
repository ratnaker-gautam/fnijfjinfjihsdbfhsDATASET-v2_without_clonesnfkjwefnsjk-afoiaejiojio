//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

int main() {
  // Initialize variables
  int a = 5, b = 3;
  
  // Bitwise AND
  printf("Bitwise AND (a & b): %d\n", a & b); // Output: 1

  // Bitwise OR
  printf("Bitwise OR (a | b): %d\n", a | b); // Output: 7

  // Bitwise XOR
  printf("Bitwise XOR (a ^ b): %d\n", a ^ b); // Output: 6

  // Bitwise NOT
  printf("Bitwise NOT (~a): %d\n", ~a); // Output: -6

  // Bitwise left shift
  printf("Bitwise left shift (a << 1): %d\n", a << 1); // Output: 10

  // Bitwise right shift
  printf("Bitwise right shift (a >> 1): %d\n", a >> 1); // Output: 2

  // Bitwise complement
  printf("Bitwise complement (~a): %d\n", ~a); // Output: -6

  // Combined bitwise operations
  int result = (a & b) | (a ^ b);
  printf("Combined bitwise operations (a & b) | (a ^ b): %d\n", result); // Output: 7

  // Bit manipulation techniques
  int mask = 0b11110000; // Create a mask to isolate the 4 most significant bits
  int filtered = a & mask; // Apply the mask to filter out unwanted bits
  printf("Bit manipulation (a & mask): %d\n", filtered); // Output: 24

  // Bitwise operations for data compression
  int compressed = a | (b << 4); // Combine two values into one integer, effectively compressing them
  printf("Bitwise operations for data compression: %d\n", compressed); // Output: 35

  // Bitwise operations for bit manipulation
  int bit = (a >> 2) & 1; // Extract a specific bit from a integer
  printf("Bit manipulation (a >> 2) & 1): %d\n", bit); // Output: 0

  // Bitwise operations for error detection
  int checksum = a ^ b; // Calculate a checksum for error detection
  printf("Bitwise operations for error detection: %d\n", checksum); // Output: 2

  // Bitwise operations for data encryption
  int encrypted = a ^ 0x55; // Encrypt a value using a simple XOR encryption
  printf("Bitwise operations for data encryption: %d\n", encrypted); // Output: 0

  return 0;
}