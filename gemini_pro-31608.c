//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: excited
#include <stdio.h>
#include <stdlib.h>

// This is a recursive function that calculates the factorial of a number.
int factorial(int n) {
  if (n <= 1) {
    return 1;
  } else {
    return n * factorial(n - 1);
  }
}


// This is a recursive function that calculates the Fibonacci sequence.
int fibonacci(int n) {
  if (n <= 1) {
    return n;
  } else {
    return fibonacci(n - 1) + fibonacci(n - 2);
  }
}

// This is a recursive function that calculates the greatest common divisor of two numbers.
int gcd(int a, int b) {
  if (b == 0) {
    return a;
  } else {
    return gcd(b, a % b);
  }
}

// This is a recursive function that calculates the sum of the digits of a number.
int sumOfDigits(int n) {
  if (n < 10) {
    return n;
  } else {
    return sumOfDigits(n / 10) + n % 10;
  }
}

// This is a recursive function that calculates the number of ways to climb a flight of stairs with n steps.
int climbStairs(int n) {
  if (n == 0) {
    return 1;
  } else if (n == 1) {
    return 1;
  } else {
    return climbStairs(n - 1) + climbStairs(n - 2);
  }
}

// This is a recursive function that calculates the number of ways to make change for a given amount of money using coins of different denominations.
int makeChange(int amount, int *coins, int numCoins) {
  if (amount == 0) {
    return 1;
  } else if (amount < 0) {
    return 0;
  } else if (numCoins == 0) {
    return 0;
  } else {
    return makeChange(amount, coins, numCoins - 1) + makeChange(amount - coins[numCoins - 1], coins, numCoins);
  }
}

// This is a recursive function that calculates the number of ways to partition a set of numbers into two subsets with equal sums.
int partition(int *numbers, int size, int sumA, int sumB) {
  if (size == 0) {
    if (sumA == sumB) {
      return 1;
    } else {
      return 0;
    }
  } else {
    return partition(numbers + 1, size - 1, sumA + numbers[0], sumB) + partition(numbers + 1, size - 1, sumA, sumB + numbers[0]);
  }
}

int main() {
  // Test the factorial function.
  printf("Factorial of 5: %d\n", factorial(5));

  // Test the Fibonacci function.
  printf("Fibonacci of 10: %d\n", fibonacci(10));

  // Test the GCD function.
  printf("GCD of 12 and 18: %d\n", gcd(12, 18));

  // Test the sum of digits function.
  printf("Sum of digits of 12345: %d\n", sumOfDigits(12345));

  // Test the climb stairs function.
  printf("Number of ways to climb 5 stairs: %d\n", climbStairs(5));

  // Test the make change function.
  int coins[] = {1, 5, 10, 25};
  printf("Number of ways to make change for 100 cents using coins [1, 5, 10, 25]: %d\n", makeChange(100, coins, 4));

  // Test the partition function.
  int numbers[] = {1, 2, 3, 4, 5};
  printf("Number of ways to partition [1, 2, 3, 4, 5] into two subsets with equal sums: %d\n", partition(numbers, 5, 0, 0));

  return 0;
}