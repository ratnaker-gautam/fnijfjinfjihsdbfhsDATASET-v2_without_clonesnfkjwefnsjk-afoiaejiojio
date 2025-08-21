//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>

int main() {
  // Define some variables
  int a = 10;
  int b = 5;
  int c;

  // Perform some basic arithmetic operations
  c = a + b;  // Addition
  printf("Addition: %d\n", c);

  c = a - b;  // Subtraction
  printf("Subtraction: %d\n", c);

  c = a * b;  // Multiplication
  printf("Multiplication: %d\n", c);

  c = a / b;  // Division
  printf("Division: %d\n", c);

  c = a % b;  // Modulus
  printf("Modulus: %d\n", c);

  // Perform some more complex arithmetic operations
  c = a + b * c;  // Order of operations
  printf("Order of operations: %d\n", c);

  c = (a + b) * c;  // Parentheses
  printf("Parentheses: %d\n", c);

  // Use the increment and decrement operators
  a++;  // Increment
  printf("Increment: %d\n", a);

  b--;  // Decrement
  printf("Decrement: %d\n", b);

  // Use the assignment operators
  c = a += b;  // Addition assignment
  printf("Addition assignment: %d\n", c);

  c = a -= b;  // Subtraction assignment
  printf("Subtraction assignment: %d\n", c);

  c = a *= b;  // Multiplication assignment
  printf("Multiplication assignment: %d\n", c);

  c = a /= b;  // Division assignment
  printf("Division assignment: %d\n", c);

  c = a %= b;  // Modulus assignment
  printf("Modulus assignment: %d\n", c);

  // Perform some bitwise operations
  c = a & b;  // Bitwise AND
  printf("Bitwise AND: %d\n", c);

  c = a | b;  // Bitwise OR
  printf("Bitwise OR: %d\n", c);

  c = a ^ b;  // Bitwise XOR
  printf("Bitwise XOR: %d\n", c);

  c = ~a;  // Bitwise NOT
  printf("Bitwise NOT: %d\n", c);

  c = a << 2;  // Bitwise left shift
  printf("Bitwise left shift: %d\n", c);

  c = a >> 2;  // Bitwise right shift
  printf("Bitwise right shift: %d\n", c);

  return 0;
}