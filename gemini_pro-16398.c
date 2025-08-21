//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>

// Paranoid-style macros.
#define PARANOID_CHECK(assertion, message) \
  if (!(assertion)) { \
    fprintf(stderr, "%s: %s\n", __FILE__, message); \
    abort(); \
  }

#define PARANOID_ASSERT(assertion) PARANOID_CHECK(assertion, "Assertion failed")

// Function to calculate the factorial of a non-negative integer.
int factorial(int n) {
  // Check that the input is non-negative.
  PARANOID_ASSERT(n >= 0);

  // Base case: factorial of 0 is 1.
  if (n == 0) {
    return 1;
  }
  // Recursive case: factorial of n is n times factorial of n-1.
  else {
    return n * factorial(n-1);
  }
}

// Function to print the first n Fibonacci numbers.
void fibonacci(int n) {
  // Check that the input is non-negative.
  PARANOID_ASSERT(n >= 0);

  // Base case: the first Fibonacci number is 0.
  if (n == 0) {
    printf("0");
  }
  // Base case: the second Fibonacci number is 1.
  else if (n == 1) {
    printf("0 1");
  }
  // Recursive case: the nth Fibonacci number is the sum of the (n-1)th and
  // (n-2)nd Fibonacci numbers.
  else {
    fibonacci(n-1);
    printf(" %d", factorial(n));
  }
}

int main() {
  // Calculate and print the factorial of 10.
  int factorial_of_10 = factorial(10);
  printf("Factorial of 10: %d\n", factorial_of_10);

  // Print the first 10 Fibonacci numbers.
  fibonacci(10);
  printf("\n");

  return 0;
}