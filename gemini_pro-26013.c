//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: genious
#include <stdio.h>
#include <stdlib.h>

// A recursive function to find the nth Fibonacci number
int fibonacci(int n) {
  if (n == 0) {
    return 0;
  } else if (n == 1) {
    return 1;
  } else {
    return fibonacci(n - 1) + fibonacci(n - 2);
  }
}

// A recursive function to print the nth Fibonacci number
void print_fibonacci(int n) {
  if (n == 0) {
    printf("0");
  } else if (n == 1) {
    printf("1");
  } else {
    print_fibonacci(n - 1);
    printf(", ");
    print_fibonacci(n - 2);
  }
}

// A recursive function to find the factorial of a number
int factorial(int n) {
  if (n == 0) {
    return 1;
  } else {
    return n * factorial(n - 1);
  }
}

// A recursive function to print the factorial of a number
void print_factorial(int n) {
  if (n == 0) {
    printf("1");
  } else {
    print_factorial(n - 1);
    printf(" * %d", n);
  }
}

// A recursive function to find the sum of the digits of a number
int sum_digits(int n) {
  if (n == 0) {
    return 0;
  } else {
    return n % 10 + sum_digits(n / 10);
  }
}

// A recursive function to print the sum of the digits of a number
void print_sum_digits(int n) {
  if (n == 0) {
    printf("0");
  } else {
    print_sum_digits(n / 10);
    printf(" + %d", n % 10);
  }
}

// A recursive function to find the greatest common divisor of two numbers
int gcd(int a, int b) {
  if (b == 0) {
    return a;
  } else {
    return gcd(b, a % b);
  }
}

// A recursive function to print the greatest common divisor of two numbers
void print_gcd(int a, int b) {
  if (b == 0) {
    printf("%d", a);
  } else {
    print_gcd(b, a % b);
  }
}

// A recursive function to find the least common multiple of two numbers
int lcm(int a, int b) {
  return (a * b) / gcd(a, b);
}

// A recursive function to print the least common multiple of two numbers
void print_lcm(int a, int b) {
  printf("%d", (a * b) / gcd(a, b));
}

// A recursive function to find the nth term of the geometric progression
double geometric_progression(int n, double a, double r) {
  if (n == 0) {
    return a;
  } else {
    return a * pow(r, n);
  }
}

// A recursive function to print the nth term of the geometric progression
void print_geometric_progression(int n, double a, double r) {
  if (n == 0) {
    printf("%.2f", a);
  } else {
    print_geometric_progression(n - 1, a, r);
    printf(", %.2f", a * pow(r, n));
  }
}

int main() {
  // Print the first 10 Fibonacci numbers
  printf("The first 10 Fibonacci numbers are:\n");
  print_fibonacci(10);
  printf("\n");

  // Print the factorial of the numbers from 1 to 10
  printf("The factorial of the numbers from 1 to 10 are:\n");
  for (int i = 1; i <= 10; i++) {
    print_factorial(i);
    printf("\n");
  }

  // Print the sum of the digits of the numbers from 1 to 100
  printf("The sum of the digits of the numbers from 1 to 100 is:\n");
  print_sum_digits(100);
  printf("\n");

  // Print the greatest common divisor of the numbers 12 and 18
  printf("The greatest common divisor of 12 and 18 is:\n");
  print_gcd(12, 18);
  printf("\n");

  // Print the least common multiple of the numbers 12 and 18
  printf("The least common multiple of 12 and 18 is:\n");
  print_lcm(12, 18);
  printf("\n");

  // Print the first 10 terms of the geometric progression with a = 2 and r = 3
  printf("The first 10 terms of the geometric progression with a = 2 and r = 3 are:\n");
  print_geometric_progression(10, 2, 3);
  printf("\n");

  return 0;
}