//LLAMA2-13B DATASET v1.0 Category: Bitwise operations ; Style: recursive
#include <stdio.h>

// Function to perform bitwise AND operation
void bitwise_and(int a, int b, int *result) {
  *result = a & b;
}

// Function to perform bitwise OR operation
void bitwise_or(int a, int b, int *result) {
  *result = a | b;
}

// Function to perform bitwise XOR operation
void bitwise_xor(int a, int b, int *result) {
  *result = a ^ b;
}

// Function to perform bitwise NOT operation
void bitwise_not(int a, int *result) {
  *result = ~a;
}

// Function to perform bitshift left operation
void bitshift_left(int a, int b, int *result) {
  *result = a << b;
}

// Function to perform bitshift right operation
void bitshift_right(int a, int b, int *result) {
  *result = a >> b;
}

int main() {
  int a = 0b11101010;
  int b = 0b10101010;
  int c = 0;

  // Perform bitwise AND operation
  bitwise_and(a, b, &c);
  printf("Bitwise AND: %04x\n", c);

  // Perform bitwise OR operation
  bitwise_or(a, b, &c);
  printf("Bitwise OR: %04x\n", c);

  // Perform bitwise XOR operation
  bitwise_xor(a, b, &c);
  printf("Bitwise XOR: %04x\n", c);

  // Perform bitwise NOT operation
  bitwise_not(a, &c);
  printf("Bitwise NOT: %04x\n", c);

  // Perform bitshift left operation
  bitshift_left(a, 2, &c);
  printf("Bitshift left: %04x\n", c);

  // Perform bitshift right operation
  bitshift_right(a, 3, &c);
  printf("Bitshift right: %04x\n", c);

  return 0;
}