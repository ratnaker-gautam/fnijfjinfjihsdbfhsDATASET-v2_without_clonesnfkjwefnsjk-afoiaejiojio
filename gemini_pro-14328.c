//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max
int random_number(int min, int max) {
  return rand() % (max - min + 1) + min;
}

// Function to check if a number is prime
int is_prime(int num) {
  if (num <= 1) {
    return 0;
  }

  for (int i = 2; i <= num / 2; ++i) {
    if (num % i == 0) {
      return 0;
    }
  }

  return 1;
}

// Function to find the greatest common divisor (GCD) of two numbers
int gcd(int a, int b) {
  if (b == 0) {
    return a;
  }

  return gcd(b, a % b);
}

// Function to find the least common multiple (LCM) of two numbers
int lcm(int a, int b) {
  return (a * b) / gcd(a, b);
}

// Function to find the factorial of a number
int factorial(int num) {
  if (num == 0) {
    return 1;
  }

  return num * factorial(num - 1);
}

// Function to find the sum of digits of a number
int sum_of_digits(int num) {
  if (num == 0) {
    return 0;
  }

  return (num % 10) + sum_of_digits(num / 10);
}

// Function to check if a number is a palindrome
int is_palindrome(int num) {
  int reversed_num = 0;
  int original_num = num;

  while (num != 0) {
    reversed_num = reversed_num * 10 + num % 10;
    num /= 10;
  }

  return original_num == reversed_num;
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random number between 1 and 100
  int num = random_number(1, 100);

  // Check if the number is prime
  if (is_prime(num)) {
    printf("%d is a prime number.\n", num);
  } else {
    printf("%d is not a prime number.\n", num);
  }

  // Find the greatest common divisor (GCD) of two numbers
  int a = random_number(1, 100);
  int b = random_number(1, 100);
  printf("The GCD of %d and %d is %d.\n", a, b, gcd(a, b));

  // Find the least common multiple (LCM) of two numbers
  printf("The LCM of %d and %d is %d.\n", a, b, lcm(a, b));

  // Find the factorial of a number
  int n = random_number(1, 10);
  printf("The factorial of %d is %d.\n", n, factorial(n));

  // Find the sum of digits of a number
  num = random_number(1, 1000);
  printf("The sum of digits of %d is %d.\n", num, sum_of_digits(num));

  // Check if a number is a palindrome
  if (is_palindrome(num)) {
    printf("%d is a palindrome.\n", num);
  } else {
    printf("%d is not a palindrome.\n", num);
  }

  return 0;
}