//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: Dennis Ritchie
/*
 * Dennis Ritchie style bitwise operations example program.
 *
 * This program demonstrates the use of bitwise operators in C.
 * It includes a variety of examples, from simple bit manipulation
 * to more complex operations.
 */

#include <stdio.h>

int main() {
  // Simple bit manipulation
  int a = 5;  // 0101 in binary
  int b = 3;  // 0011 in binary

  // Bitwise AND (&)
  // The bitwise AND operator (&) performs a logical AND operation on two binary numbers.
  // It returns a binary number that is 1 if both bits are 1, and 0 otherwise.
  int c = a & b;  // 0001 in binary

  // Bitwise OR (|)
  // The bitwise OR operator (|) performs a logical OR operation on two binary numbers.
  // It returns a binary number that is 1 if either bit is 1, and 0 otherwise.
  int d = a | b;  // 0111 in binary

  // Bitwise XOR (^)
  // The bitwise XOR operator (^) performs a logical XOR operation on two binary numbers.
  // It returns a binary number that is 1 if exactly one bit is 1, and 0 otherwise.
  int e = a ^ b;  // 0110 in binary

  // Bitwise NOT (~)
  // The bitwise NOT operator (~) performs a logical NOT operation on a binary number.
  // It returns a binary number that is the opposite of the input number.
  int f = ~a;  // 1010 in binary

  // Bitwise left shift (<<)
  // The bitwise left shift operator (<<) shifts the bits of a binary number to the left.
  // It returns a binary number that is shifted by the specified number of bits.
  int g = a << 2;  // 10100 in binary

  // Bitwise right shift (>>)
  // The bitwise right shift operator (>>) shifts the bits of a binary number to the right.
  // It returns a binary number that is shifted by the specified number of bits.
  int h = a >> 2;  // 0001 in binary

  // More complex operations
  // The following examples demonstrate more complex operations using bitwise operators.

  // Check if a number is even
  int is_even = !(a & 1);  // 1 if a is even, 0 if a is odd

  // Check if a number is a power of 2
  int is_power_of_2 = !(a & (a - 1));  // 1 if a is a power of 2, 0 otherwise

  // Find the greatest common divisor (GCD) of two numbers
  int gcd = a;
  while (b) {
    gcd = b;
    b = a % b;
    a = gcd;
  }

  // Find the least common multiple (LCM) of two numbers
  int lcm = (a * b) / gcd;

  // Print the results
  printf("a = %d\n", a);
  printf("b = %d\n", b);
  printf("c = %d\n", c);
  printf("d = %d\n", d);
  printf("e = %d\n", e);
  printf("f = %d\n", f);
  printf("g = %d\n", g);
  printf("h = %d\n", h);
  printf("is_even = %d\n", is_even);
  printf("is_power_of_2 = %d\n", is_power_of_2);
  printf("gcd = %d\n", gcd);
  printf("lcm = %d\n", lcm);

  return 0;
}