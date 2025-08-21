//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: active
#include <stdio.h>
#include <stdlib.h>

// Function to calculate the factorial of a number
int factorial(int n) {
  if (n == 0) {
    return 1;
  }
  return n * factorial(n - 1);
}

// Function to print the Fibonacci sequence up to a given number
void fibonacci(int n) {
  if (n == 0) {
    printf("0 ");
  } else if (n == 1) {
    printf("1 ");
  } else {
    fibonacci(n - 1);
    fibonacci(n - 2);
    printf("%d ", n);
  }
}

// Function to print the Tower of Hanoi sequence
void towerOfHanoi(int n, char from, char to, char aux) {
  if (n == 1) {
    printf("Move disk 1 from %c to %c\n", from, to);
  } else {
    towerOfHanoi(n - 1, from, aux, to);
    printf("Move disk %d from %c to %c\n", n, from, to);
    towerOfHanoi(n - 1, aux, to, from);
  }
}

// Function to calculate the sum of the digits of a number
int sumOfDigits(int n) {
  if (n == 0) {
    return 0;
  }
  return (n % 10) + sumOfDigits(n / 10);
}

// Function to check if a number is prime
int isPrime(int n) {
  if (n <= 1) {
    return 0;
  }
  for (int i = 2; i <= n / 2; i++) {
    if (n % i == 0) {
      return 0;
    }
  }
  return 1;
}

// Function to print the prime numbers up to a given number
void printPrimes(int n) {
  if (n > 1) {
    printf("2 ");
  }
  for (int i = 3; i <= n; i += 2) {
    if (isPrime(i)) {
      printf("%d ", i);
    }
  }
}

int main() {
  // Print the factorial of a number
  printf("Factorial of 5 is %d\n", factorial(5));

  // Print the Fibonacci sequence up to 10
  printf("Fibonacci sequence: ");
  fibonacci(10);
  printf("\n");

  // Print the Tower of Hanoi sequence
  printf("Tower of Hanoi with 3 disks:\n");
  towerOfHanoi(3, 'A', 'C', 'B');

  // Calculate the sum of the digits of a number
  printf("Sum of the digits of 1234 is %d\n", sumOfDigits(1234));

  // Check if a number is prime
  printf("17 is prime: %d\n", isPrime(17));

  // Print the prime numbers up to 100
  printf("Prime numbers up to 100: ");
  printPrimes(100);
  printf("\n");

  return 0;
}