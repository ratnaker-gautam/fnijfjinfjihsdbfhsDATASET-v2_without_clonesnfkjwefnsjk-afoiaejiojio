//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: modular
#include <stdio.h>
#include <stdlib.h>

// Function to perform bitwise AND operation
int bitwiseAND(int a, int b) {
  return a & b;
}

// Function to perform bitwise OR operation
int bitwiseOR(int a, int b) {
  return a | b;
}

// Function to perform bitwise XOR operation
int bitwiseXOR(int a, int b) {
  return a ^ b;
}

// Function to perform bitwise NOT operation
int bitwiseNOT(int a) {
  return ~a;
}

// Function to perform bitwise left shift operation
int bitwiseLeftShift(int a, int b) {
  return a << b;
}

// Function to perform bitwise right shift operation
int bitwiseRightShift(int a, int b) {
  return a >> b;
}

// Function to print the binary representation of a number
void printBinary(int a) {
  int i;
  for (i = 31; i >= 0; i--) {
    printf("%d", (a >> i) & 1);
  }
  printf("\n");
}

int main() {
  int a = 10;
  int b = 5;

  printf("Bitwise AND of %d and %d is %d\n", a, b, bitwiseAND(a, b));
  printf("Bitwise OR of %d and %d is %d\n", a, b, bitwiseOR(a, b));
  printf("Bitwise XOR of %d and %d is %d\n", a, b, bitwiseXOR(a, b));
  printf("Bitwise NOT of %d is %d\n", a, bitwiseNOT(a));
  printf("Bitwise left shift of %d by 2 is %d\n", a, bitwiseLeftShift(a, 2));
  printf("Bitwise right shift of %d by 2 is %d\n", a, bitwiseRightShift(a, 2));

  printf("Binary representation of %d is ", a);
  printBinary(a);
  printf("Binary representation of %d is ", b);
  printBinary(b);

  return 0;
}