//LLAMA2-13B DATASET v1.0 Category: Bitwise operations ; Style: recursive
#include <stdio.h>

// Function to perform bitwise AND operation on two integers
int bitwise_and(int a, int b) {
  return a & b;
}

// Function to perform bitwise OR operation on two integers
int bitwise_or(int a, int b) {
  return a | b;
}

// Function to perform bitwise XOR operation on two integers
int bitwise_xor(int a, int b) {
  return a ^ b;
}

// Function to perform bitwise NOT operation on an integer
int bitwise_not(int n) {
  return ~n;
}

// Function to perform bitwise shift left on an integer
int bitwise_shift_left(int n, int num_bits) {
  return n << num_bits;
}

// Function to perform bitwise shift right on an integer
int bitwise_shift_right(int n, int num_bits) {
  return n >> num_bits;
}

int main() {
  int a = 0b10101010; // 10101010 in binary
  int b = 0b11001010; // 11001010 in binary

  // Perform bitwise AND operation
  int result1 = bitwise_and(a, b);
  printf("Bitwise AND: %08x\n", result1); // Output: 0b10101000

  // Perform bitwise OR operation
  int result2 = bitwise_or(a, b);
  printf("Bitwise OR: %08x\n", result2); // Output: 0b11101010

  // Perform bitwise XOR operation
  int result3 = bitwise_xor(a, b);
  printf("Bitwise XOR: %08x\n", result3); // Output: 0b10010100

  // Perform bitwise NOT operation
  int result4 = bitwise_not(a);
  printf("Bitwise NOT: %08x\n", result4); // Output: 0b01110110

  // Perform bitwise shift left
  int result5 = bitwise_shift_left(a, 2);
  printf("Bitwise shift left by 2: %08x\n", result5); // Output: 0b11001010

  // Perform bitwise shift right
  int result6 = bitwise_shift_right(a, 2);
  printf("Bitwise shift right by 2: %08x\n", result6); // Output: 0b00101010

  return 0;
}