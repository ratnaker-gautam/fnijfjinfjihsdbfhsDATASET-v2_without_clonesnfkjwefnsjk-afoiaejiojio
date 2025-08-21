//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: modular
#include <stdio.h>
#include <stdlib.h>

// Function to calculate the sum of two numbers
int add(int a, int b) {
  return a + b;
}

// Function to calculate the difference of two numbers
int subtract(int a, int b) {
  return a - b;
}

// Function to calculate the product of two numbers
int multiply(int a, int b) {
  return a * b;
}

// Function to calculate the quotient of two numbers
int divide(int a, int b) {
  return a / b;
}

// Function to calculate the remainder of two numbers
int modulo(int a, int b) {
  return a % b;
}

// Function to calculate the absolute value of a number
int abs(int a) {
  if (a < 0) {
    return -a;
  } else {
    return a;
  }
}

// Function to calculate the square root of a number
int sqrt(int a) {
  int guess = 1;
  while (guess * guess <= a) {
    guess++;
  }
  return guess - 1;
}

// Function to calculate the factorial of a number
int factorial(int a) {
  int result = 1;
  for (int i = 1; i <= a; i++) {
    result *= i;
  }
  return result;
}

// Function to calculate the Fibonacci sequence
int fibonacci(int n) {
  if (n <= 1) {
    return n;
  } else {
    return fibonacci(n - 1) + fibonacci(n - 2);
  }
}

// Function to calculate the sum of the digits of a number
int sumDigits(int a) {
  int sum = 0;
  while (a > 0) {
    sum += a % 10;
    a /= 10;
  }
  return sum;
}

// Function to calculate the reverse of a number
int reverse(int a) {
  int reversed = 0;
  while (a > 0) {
    reversed = reversed * 10 + a % 10;
    a /= 10;
  }
  return reversed;
}

// Function to calculate the greatest common divisor of two numbers
int gcd(int a, int b) {
  while (b != 0) {
    int temp = b;
    b = a % b;
    a = temp;
  }
  return a;
}

// Function to calculate the least common multiple of two numbers
int lcm(int a, int b) {
  return a * b / gcd(a, b);
}

int main() {
  int a = 10;
  int b = 5;

  printf("The sum of %d and %d is %d\n", a, b, add(a, b));
  printf("The difference of %d and %d is %d\n", a, b, subtract(a, b));
  printf("The product of %d and %d is %d\n", a, b, multiply(a, b));
  printf("The quotient of %d and %d is %d\n", a, b, divide(a, b));
  printf("The remainder of %d and %d is %d\n", a, b, modulo(a, b));
  printf("The absolute value of %d is %d\n", a, abs(a));
  printf("The square root of %d is %d\n", a, sqrt(a));
  printf("The factorial of %d is %d\n", a, factorial(a));
  printf("The %dth Fibonacci number is %d\n", a, fibonacci(a));
  printf("The sum of the digits of %d is %d\n", a, sumDigits(a));
  printf("The reverse of %d is %d\n", a, reverse(a));
  printf("The greatest common divisor of %d and %d is %d\n", a, b, gcd(a, b));
  printf("The least common multiple of %d and %d is %d\n", a, b, lcm(a, b));

  return 0;
}