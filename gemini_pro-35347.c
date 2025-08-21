//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the Fibonacci sequence
int fibonacci(int n) {
  if (n <= 1) {
    return n;
  } else {
    return fibonacci(n-1) + fibonacci(n-2);
  }
}

// Define the factorial function
int factorial(int n) {
  if (n == 0) {
    return 1;
  } else {
    return n * factorial(n-1);
  }
}

// Define the greatest common divisor function
int gcd(int a, int b) {
  if (b == 0) {
    return a;
  } else {
    return gcd(b, a % b);
  }
}

// Define the least common multiple function
int lcm(int a, int b) {
  return a * b / gcd(a, b);
}

// Define the prime number checking function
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

// Define the perfect number checking function
int is_perfect(int n) {
  int sum = 0;
  for (int i = 1; i < n; i++) {
    if (n % i == 0) {
      sum += i;
    }
  }
  return sum == n;
}

// Define the amicable number checking function
int is_amicable(int a, int b) {
  int sum_a = 0;
  for (int i = 1; i < a; i++) {
    if (a % i == 0) {
      sum_a += i;
    }
  }
  int sum_b = 0;
  for (int i = 1; i < b; i++) {
    if (b % i == 0) {
      sum_b += i;
    }
  }
  return sum_a == b && sum_b == a;
}

// Define the main function
int main() {
  // Print the Fibonacci sequence
  printf("Fibonacci sequence:\n");
  for (int i = 0; i < 10; i++) {
    printf("%d ", fibonacci(i));
  }
  printf("\n\n");

  // Print the factorial of numbers
  printf("Factorial of numbers:\n");
  for (int i = 0; i < 10; i++) {
    printf("%d! = %d\n", i, factorial(i));
  }
  printf("\n\n");

  // Print the greatest common divisor of numbers
  printf("Greatest common divisor of numbers:\n");
  printf("gcd(12, 18) = %d\n", gcd(12, 18));
  printf("gcd(21, 14) = %d\n", gcd(21, 14));
  printf("gcd(30, 24) = %d\n", gcd(30, 24));
  printf("\n\n");

  // Print the least common multiple of numbers
  printf("Least common multiple of numbers:\n");
  printf("lcm(12, 18) = %d\n", lcm(12, 18));
  printf("lcm(21, 14) = %d\n", lcm(21, 14));
  printf("lcm(30, 24) = %d\n", lcm(30, 24));
  printf("\n\n");

  // Print the prime numbers
  printf("Prime numbers:\n");
  for (int i = 2; i < 100; i++) {
    if (is_prime(i)) {
      printf("%d ", i);
    }
  }
  printf("\n\n");

  // Print the perfect numbers
  printf("Perfect numbers:\n");
  for (int i = 1; i < 1000; i++) {
    if (is_perfect(i)) {
      printf("%d ", i);
    }
  }
  printf("\n\n");

  // Print the amicable numbers
  printf("Amicable numbers:\n");
  for (int a = 1; a < 1000; a++) {
    for (int b = a + 1; b < 1000; b++) {
      if (is_amicable(a, b)) {
        printf("(%d, %d) ", a, b);
      }
    }
  }
  printf("\n\n");

  return 0;
}