//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

// Function to find the factorial of a number using recursion
int factorial(int n) {
  if (n == 0) {
    return 1;
  } else {
    return n * factorial(n - 1);
  }
}

// Function to find the nth Fibonacci number using recursion
int fibonacci(int n) {
  if (n == 0 || n == 1) {
    return n;
  } else {
    return fibonacci(n - 1) + fibonacci(n - 2);
  }
}

// Function to find the sum of digits of a number using recursion
int sumOfDigits(int n) {
  if (n == 0) {
    return 0;
  } else {
    return n % 10 + sumOfDigits(n / 10);
  }
}

// Function to reverse a string using recursion
char *reverseString(char *str) {
  if (*str == '\0') {
    return str;
  } else {
    char *rest = reverseString(str + 1);
    *str = *(str + 1);
    *(str + 1) = *str;
    return rest;
  }
}

// Function to check if a number is prime using recursion
int isPrime(int n) {
  if (n == 2) {
    return 1;
  } else if (n % 2 == 0 || n <= 1) {
    return 0;
  } else {
    return isPrime(n - 2);
  }
}

// Function to find the greatest common divisor of two numbers using recursion
int gcd(int a, int b) {
  if (b == 0) {
    return a;
  } else {
    return gcd(b, a % b);
  }
}

// Function to find the least common multiple of two numbers using recursion
int lcm(int a, int b) {
  return (a * b) / gcd(a, b);
}

// Function to find the nth term of the geometric progression using recursion
int geometricProgression(int a, int r, int n) {
  if (n == 1) {
    return a;
  } else {
    return a * r * geometricProgression(a, r, n - 1);
  }
}

// Function to find the nth term of the arithmetic progression using recursion
int arithmeticProgression(int a, int d, int n) {
  if (n == 1) {
    return a;
  } else {
    return a + d * (n - 1);
  }
}

// Function to find the sum of the first n natural numbers using recursion
int sumOfNaturalNumbers(int n) {
  if (n == 1) {
    return 1;
  } else {
    return n + sumOfNaturalNumbers(n - 1);
  }
}

// Function to find the sum of the first n odd natural numbers using recursion
int sumOfOddNaturalNumbers(int n) {
  if (n == 1) {
    return 1;
  } else {
    return 2 * n - 1 + sumOfOddNaturalNumbers(n - 1);
  }
}

// Function to find the sum of the first n even natural numbers using recursion
int sumOfEvenNaturalNumbers(int n) {
  if (n == 1) {
    return 2;
  } else {
    return 2 * n + sumOfEvenNaturalNumbers(n - 1);
  }
}

int main() {
  printf("Factorial of 5: %d\n", factorial(5));
  printf("Fibonacci number for 8: %d\n", fibonacci(8));
  printf("Sum of digits of 12345: %d\n", sumOfDigits(12345));
  char str[] = "Hello";
  printf("Reverse of %s: %s\n", str, reverseString(str));
  printf("Is 7 prime? %d\n", isPrime(7));
  printf("Is 12 prime? %d\n", isPrime(12));
  printf("GCD of 12 and 18: %d\n", gcd(12, 18));
  printf("LCM of 12 and 18: %d\n", lcm(12, 18));
  printf("7th term of the geometric progression with a = 2 and r = 3: %d\n",
         geometricProgression(2, 3, 7));
  printf("7th term of the arithmetic progression with a = 2 and d = 3: %d\n",
         arithmeticProgression(2, 3, 7));
  printf("Sum of the first 10 natural numbers: %d\n", sumOfNaturalNumbers(10));
  printf("Sum of the first 10 odd natural numbers: %d\n", sumOfOddNaturalNumbers(10));
  printf("Sum of the first 10 even natural numbers: %d\n", sumOfEvenNaturalNumbers(10));
  return 0;
}