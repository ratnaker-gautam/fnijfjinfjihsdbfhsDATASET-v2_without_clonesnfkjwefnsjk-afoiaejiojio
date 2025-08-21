//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: dynamic
// Dynamic Bitwise Operations Example

#include <stdio.h>
#include <stdlib.h>

// Function to perform bitwise AND operation
int bitwise_and(int a, int b) {
  return a & b;
}

// Function to perform bitwise OR operation
int bitwise_or(int a, int b) {
  return a | b;
}

// Function to perform bitwise XOR operation
int bitwise_xor(int a, int b) {
  return a ^ b;
}

// Function to perform bitwise NOT operation
int bitwise_not(int a) {
  return ~a;
}

// Function to perform left shift operation
int bitwise_left_shift(int a, int b) {
  return a << b;
}

// Function to perform right shift operation
int bitwise_right_shift(int a, int b) {
  return a >> b;
}

// Main function
int main() {
  // Initialize variables
  int a = 5;
  int b = 10;

  // Perform bitwise operations
  int result_and = bitwise_and(a, b);
  int result_or = bitwise_or(a, b);
  int result_xor = bitwise_xor(a, b);
  int result_not = bitwise_not(a);
  int result_left_shift = bitwise_left_shift(a, 2);
  int result_right_shift = bitwise_right_shift(a, 2);

  // Print results
  printf("Bitwise AND: %d\n", result_and);
  printf("Bitwise OR: %d\n", result_or);
  printf("Bitwise XOR: %d\n", result_xor);
  printf("Bitwise NOT: %d\n", result_not);
  printf("Bitwise Left Shift: %d\n", result_left_shift);
  printf("Bitwise Right Shift: %d\n", result_right_shift);

  return 0;
}