//GEMINI-pro DATASET v1.0 Category: Pattern printing ; Style: recursive
#include <stdio.h>

// Function to recursively print the multiplication table of a number n
void printMultiplicationTable(int n, int i) {
  if (i > 10) {
    return;
  } else {
    printf("%d x %d = %d\n", n, i, n * i);
    printMultiplicationTable(n, i + 1);
  }
}

// Function to recursively print the Fibonacci sequence
void printFibonacciSequence(int n, int a, int b) {
  if (n == 0) {
    return;
  } else {
    printf("%d ", a);
    printFibonacciSequence(n - 1, b, a + b);
  }
}

// Function to recursively print the factorial of a number n
void printFactorial(int n, int i, int factorial) {
  if (i > n) {
    printf("Factorial of %d is %d\n", n, factorial);
    return;
  } else {
    factorial *= i;
    printFactorial(n, i + 1, factorial);
  }
}

// Function to recursively print the sum of the digits of a number n
void printSumOfDigits(int n, int sum) {
  if (n == 0) {
    printf("Sum of digits of %d is %d\n", n, sum);
    return;
  } else {
    sum += n % 10;
    printSumOfDigits(n / 10, sum);
  }
}

// Function to recursively print the reverse of a number n
void printReverseOfNumber(int n, int reversedNumber) {
  if (n == 0) {
    printf("Reverse of %d is %d\n", n, reversedNumber);
    return;
  } else {
    reversedNumber = reversedNumber * 10 + n % 10;
    printReverseOfNumber(n / 10, reversedNumber);
  }
}

int main() {
  // Print the multiplication table of 5
  printMultiplicationTable(5, 1);

  // Print the Fibonacci sequence of 10 terms
  printFibonacciSequence(10, 0, 1);

  // Print the factorial of 5
  printFactorial(5, 1, 1);

  // Print the sum of the digits of 12345
  printSumOfDigits(12345, 0);

  // Print the reverse of 12345
  printReverseOfNumber(12345, 0);

  return 0;
}