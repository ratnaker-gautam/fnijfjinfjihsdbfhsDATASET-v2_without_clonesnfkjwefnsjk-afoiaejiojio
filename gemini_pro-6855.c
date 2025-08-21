//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: introspective
#include <stdio.h>

// A recursive function to calculate the nth Fibonacci number
int fibonacci(int n) {
  if (n == 0) {
    return 0;
  } else if (n == 1) {
    return 1;
  } else {
    // The nth Fibonacci number is the sum of the (n-1)th and (n-2)th Fibonacci numbers
    return fibonacci(n - 1) + fibonacci(n - 2);
  }
}

// A function to print the first n Fibonacci numbers
void printFibonacciNumbers(int n) {
  for (int i = 0; i < n; i++) {
    printf("%d ", fibonacci(i));
  }
}

// A function to calculate the factorial of a number
int factorial(int n) {
  if (n == 0) {
    return 1;
  } else {
    // The factorial of a number is the product of that number and the factorial of the previous number
    return n * factorial(n - 1);
  }
}

// A function to print the factorial of a number
void printFactorial(int n) {
  printf("%d! = %d\n", n, factorial(n));
}

// A function to calculate the sum of the digits of a number
int sumOfDigits(int n) {
  if (n == 0) {
    return 0;
  } else {
    // The sum of the digits of a number is the sum of the last digit and the sum of the digits of the remaining number
    return (n % 10) + sumOfDigits(n / 10);
  }
}

// A function to print the sum of the digits of a number
void printSumOfDigits(int n) {
  printf("The sum of the digits of %d is %d\n", n, sumOfDigits(n));
}

// A function to calculate the greatest common divisor of two numbers
int gcd(int a, int b) {
  if (b == 0) {
    return a;
  } else {
    // The greatest common divisor of two numbers is the greatest common divisor of the second number and the remainder of the first number divided by the second number
    return gcd(b, a % b);
  }
}

// A function to print the greatest common divisor of two numbers
void printGCD(int a, int b) {
  printf("The greatest common divisor of %d and %d is %d\n", a, b, gcd(a, b));
}

int main() {
  // Print the first 10 Fibonacci numbers
  printf("The first 10 Fibonacci numbers are: ");
  printFibonacciNumbers(10);
  printf("\n");

  // Print the factorial of 5
  printFactorial(5);

  // Print the sum of the digits of 12345
  printSumOfDigits(12345);

  // Print the greatest common divisor of 12 and 18
  printGCD(12, 18);

  return 0;
}