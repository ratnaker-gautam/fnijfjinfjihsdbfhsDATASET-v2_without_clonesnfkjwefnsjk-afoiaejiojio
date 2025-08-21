//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: Ada Lovelace
#include <stdio.h>

// Function to calculate the bitwise AND of two numbers
int bitwiseAND(int a, int b) {
  return a & b;
}

// Function to calculate the bitwise OR of two numbers
int bitwiseOR(int a, int b) {
  return a | b;
}

// Function to calculate the bitwise XOR of two numbers
int bitwiseXOR(int a, int b) {
  return a ^ b;
}

// Function to calculate the bitwise NOT of a number
int bitwiseNOT(int a) {
  return ~a;
}

// Function to calculate the bitwise left shift of a number
int bitwiseLeftShift(int a, int b) {
  return a << b;
}

// Function to calculate the bitwise right shift of a number
int bitwiseRightShift(int a, int b) {
  return a >> b;
}

int main() {
  int a = 5;
  int b = 3;

  // Calculate the bitwise AND of a and b
  int andResult = bitwiseAND(a, b);

  // Calculate the bitwise OR of a and b
  int orResult = bitwiseOR(a, b);

  // Calculate the bitwise XOR of a and b
  int xorResult = bitwiseXOR(a, b);

  // Calculate the bitwise NOT of a
  int notResult = bitwiseNOT(a);

  // Calculate the bitwise left shift of a by 2 bits
  int leftShiftResult = bitwiseLeftShift(a, 2);

  // Calculate the bitwise right shift of a by 2 bits
  int rightShiftResult = bitwiseRightShift(a, 2);

  // Print the results
  printf("Bitwise AND of %d and %d is %d\n", a, b, andResult);
  printf("Bitwise OR of %d and %d is %d\n", a, b, orResult);
  printf("Bitwise XOR of %d and %d is %d\n", a, b, xorResult);
  printf("Bitwise NOT of %d is %d\n", a, notResult);
  printf("Bitwise left shift of %d by 2 bits is %d\n", a, leftShiftResult);
  printf("Bitwise right shift of %d by 2 bits is %d\n", a, rightShiftResult);

  return 0;
}