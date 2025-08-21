//LLAMA2-13B DATASET v1.0 Category: Bitwise operations ; Style: recursive
#include <stdio.h>

// Function to perform bitwise AND operation
void bitwise_and(int a, int b, int *result) {
  if (a == 0 || b == 0) {
    *result = 0;
    return;
  }

  // Perform bitwise AND operation
  *result = a & b;

  // Recursively call the function for the remaining bits
  bitwise_and(a >> 1, b >> 1, result);
}

// Function to perform bitwise OR operation
void bitwise_or(int a, int b, int *result) {
  if (a == 0 || b == 0) {
    *result = 0;
    return;
  }

  // Perform bitwise OR operation
  *result = a | b;

  // Recursively call the function for the remaining bits
  bitwise_or(a >> 1, b >> 1, result);
}

// Function to perform bitwise XOR operation
void bitwise_xor(int a, int b, int *result) {
  if (a == 0 || b == 0) {
    *result = 0;
    return;
  }

  // Perform bitwise XOR operation
  *result = a ^ b;

  // Recursively call the function for the remaining bits
  bitwise_xor(a >> 1, b >> 1, result);
}

int main() {
  int a = 0x12345678, b = 0x23456789, result;

  // Perform bitwise operations
  bitwise_and(a, b, &result);
  bitwise_or(a, b, &result);
  bitwise_xor(a, b, &result);

  // Print the result
  printf("Result: %08x\n", result);

  return 0;
}