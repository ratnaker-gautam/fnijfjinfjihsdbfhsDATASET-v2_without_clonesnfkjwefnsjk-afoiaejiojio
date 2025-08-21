//GEMINI-pro DATASET v1.0 Category: Prime Number Generator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Function to check if a number is prime
bool isPrime(int n) {
  if (n <= 1) {
    return false;
  }
  for (int i = 2; i <= n / 2; ++i) {
    if (n % i == 0) {
      return false;
    }
  }
  return true;
}

// Function to generate all prime numbers up to a given number
void generatePrimes(int n) {
  for (int i = 2; i <= n; ++i) {
    if (isPrime(i)) {
      printf("%d ", i);
    }
  }
  printf("\n");
}

// Function to print the prime factors of a given number
void printPrimeFactors(int n) {
  printf("Prime factors of %d: ", n);
  for (int i = 2; i <= n; ++i) {
    if (isPrime(i) && n % i == 0) {
      printf("%d ", i);
    }
  }
  printf("\n");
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

// Function to check if a number is perfect
bool isPerfect(int n) {
  int sum = 0;
  for (int i = 1; i < n; ++i) {
    if (n % i == 0) {
      sum += i;
    }
  }
  return sum == n;
}

// Function to find all perfect numbers up to a given number
void generatePerfectNumbers(int n) {
  printf("Perfect numbers up to %d: ", n);
  for (int i = 2; i <= n; ++i) {
    if (isPerfect(i)) {
      printf("%d ", i);
    }
  }
  printf("\n");
}

// Main function
int main(void) {
  // Generate all prime numbers up to 100
  generatePrimes(100);

  // Print the prime factors of 60
  printPrimeFactors(60);

  // Find the GCD and LCM of 12 and 18
  printf("GCD of 12 and 18: %d\n", gcd(12, 18));
  printf("LCM of 12 and 18: %d\n", lcm(12, 18));

  // Check if 28 is a perfect number
  printf("Is 28 a perfect number? %s\n", isPerfect(28) ? "Yes" : "No");

  // Generate all perfect numbers up to 1000
  generatePerfectNumbers(1000);

  return 0;
}