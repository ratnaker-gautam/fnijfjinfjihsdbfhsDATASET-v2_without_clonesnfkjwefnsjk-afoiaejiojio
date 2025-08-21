//GEMINI-pro DATASET v1.0 Category: Performance-Critical Component ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

// Function to calculate the factorial of a number
int factorial(int n) {
  if (n == 0) {
    return 1;
  } else {
    return n * factorial(n - 1);
  }
}

// Function to calculate the nth Fibonacci number
int fibonacci(int n) {
  if (n == 0) {
    return 0;
  } else if (n == 1) {
    return 1;
  } else {
    return fibonacci(n - 1) + fibonacci(n - 2);
  }
}

// Function to calculate the sum of the first n natural numbers
int sum_of_naturals(int n) {
  if (n == 0) {
    return 0;
  } else {
    return n + sum_of_naturals(n - 1);
  }
}

// Function to calculate the power of a number
int power(int base, int exponent) {
  if (exponent == 0) {
    return 1;
  } else {
    return base * power(base, exponent - 1);
  }
}

// Function to calculate the greatest common divisor of two numbers
int gcd(int a, int b) {
  if (b == 0) {
    return a;
  } else {
    return gcd(b, a % b);
  }
}

// Function to calculate the least common multiple of two numbers
int lcm(int a, int b) {
  return (a * b) / gcd(a, b);
}

// Function to calculate the number of digits in a number
int num_digits(int n) {
  if (n == 0) {
    return 0;
  } else {
    return 1 + num_digits(n / 10);
  }
}

// Function to reverse a number
int reverse_number(int n) {
  if (n == 0) {
    return 0;
  } else {
    return (n % 10) * power(10, num_digits(n) - 1) + reverse_number(n / 10);
  }
}

// Function to check if a number is prime
int is_prime(int n) {
  if (n <= 1) {
    return 0;
  } else if (n <= 3) {
    return 1;
  } else if (n % 2 == 0 || n % 3 == 0) {
    return 0;
  } else {
    int i = 5;
    while (i * i <= n) {
      if (n % i == 0 || n % (i + 2) == 0) {
        return 0;
      }
      i += 6;
    }
    return 1;
  }
}

int main() {
  // Print the factorial of 5
  printf("Factorial of 5: %d\n", factorial(5));

  // Print the 10th Fibonacci number
  printf("10th Fibonacci number: %d\n", fibonacci(10));

  // Print the sum of the first 10 natural numbers
  printf("Sum of the first 10 natural numbers: %d\n", sum_of_naturals(10));

  // Print the power of 2 raised to the power of 10
  printf("Power of 2 raised to the power of 10: %d\n", power(2, 10));

  // Print the greatest common divisor of 12 and 18
  printf("Greatest common divisor of 12 and 18: %d\n", gcd(12, 18));

  // Print the least common multiple of 12 and 18
  printf("Least common multiple of 12 and 18: %d\n", lcm(12, 18));

  // Print the number of digits in 12345
  printf("Number of digits in 12345: %d\n", num_digits(12345));

  // Print the reverse of 12345
  printf("Reverse of 12345: %d\n", reverse_number(12345));

  // Print if 12345 is prime or not
  printf("Is 12345 prime? %d\n", is_prime(12345));

  return 0;
}