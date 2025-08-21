//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the factorial of a number
int factorial(int num) {
  int fact = 1;
  for (int i = 1; i <= num; i++) {
    fact *= i;
  }
  return fact;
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

// Function to calculate the greatest common divisor (GCD) of two numbers
int gcd(int a, int b) {
  if (b == 0) {
    return a;
  } else {
    return gcd(b, a % b);
  }
}

// Function to calculate the least common multiple (LCM) of two numbers
int lcm(int a, int b) {
  return (a * b) / gcd(a, b);
}

// Function to calculate the sum of the digits of a number
int sum_of_digits(int num) {
  int sum = 0;
  while (num > 0) {
    sum += num % 10;
    num /= 10;
  }
  return sum;
}

// Function to check if a number is prime
int is_prime(int num) {
  if (num <= 1) {
    return 0;
  }
  for (int i = 2; i <= sqrt(num); i++) {
    if (num % i == 0) {
      return 0;
    }
  }
  return 1;
}

// Function to calculate the nth prime number
int nth_prime(int n) {
  int count = 0;
  int num = 2;
  while (count < n) {
    if (is_prime(num)) {
      count++;
    }
    num++;
  }
  return num - 1;
}

// Function to check if a number is a palindrome
int is_palindrome(int num) {
  int reversed_num = 0;
  int original_num = num;
  while (num > 0) {
    reversed_num = reversed_num * 10 + num % 10;
    num /= 10;
  }
  return original_num == reversed_num;
}

// Function to calculate the nth harmonic number
double harmonic_number(int n) {
  double sum = 0.0;
  for (int i = 1; i <= n; i++) {
    sum += 1.0 / i;
  }
  return sum;
}

// Function to calculate the nth Catalan number
int catalan_number(int n) {
  if (n == 0) {
    return 1;
  } else {
    int sum = 0;
    for (int i = 0; i < n; i++) {
      sum += catalan_number(i) * catalan_number(n - i - 1);
    }
    return sum;
  }
}

int main() {
  // Print the factorial of 5
  printf("Factorial of 5: %d\n", factorial(5));

  // Print the 10th Fibonacci number
  printf("10th Fibonacci number: %d\n", fibonacci(10));

  // Print the GCD of 12 and 18
  printf("GCD of 12 and 18: %d\n", gcd(12, 18));

  // Print the LCM of 12 and 18
  printf("LCM of 12 and 18: %d\n", lcm(12, 18));

  // Print the sum of the digits of 12345
  printf("Sum of the digits of 12345: %d\n", sum_of_digits(12345));

  // Print if 17 is prime
  printf("Is 17 prime? %d\n", is_prime(17));

  // Print the 10th prime number
  printf("10th prime number: %d\n", nth_prime(10));

  // Print if 121 is a palindrome
  printf("Is 121 a palindrome? %d\n", is_palindrome(121));

  // Print the 10th harmonic number
  printf("10th harmonic number: %.6f\n", harmonic_number(10));

  // Print the 10th Catalan number
  printf("10th Catalan number: %d\n", catalan_number(10));

  return 0;
}