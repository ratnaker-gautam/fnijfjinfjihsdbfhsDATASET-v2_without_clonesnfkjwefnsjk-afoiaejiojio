//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

// Function to print a string in reverse order
void reverse_string(char *str) {
  if (*str) {
    reverse_string(str + 1);
    putchar(*str);
  }
}

// Function to print a number in reverse order
void reverse_number(int num) {
  if (num) {
    reverse_number(num / 10);
    putchar(num % 10 + '0');
  }
}

// Function to compute the factorial of a number
int factorial(int num) {
  if (num == 0) {
    return 1;
  } else {
    return num * factorial(num - 1);
  }
}

// Function to compute the Fibonacci sequence
int fibonacci(int num) {
  if (num <= 1) {
    return num;
  } else {
    return fibonacci(num - 1) + fibonacci(num - 2);
  }
}

// Function to compute the greatest common divisor of two numbers
int gcd(int a, int b) {
  if (b == 0) {
    return a;
  } else {
    return gcd(b, a % b);
  }
}

// Function to compute the least common multiple of two numbers
int lcm(int a, int b) {
  return a * b / gcd(a, b);
}

// Function to check if a number is prime
int is_prime(int num) {
  if (num <= 1) {
    return 0;
  } else if (num <= 3) {
    return 1;
  } else if (num % 2 == 0 || num % 3 == 0) {
    return 0;
  } else {
    int i = 5;
    while (i * i <= num) {
      if (num % i == 0 || num % (i + 2) == 0) {
        return 0;
      }
      i += 6;
    }
    return 1;
  }
}

// Function to find the sum of the digits of a number
int sum_digits(int num) {
  if (num == 0) {
    return 0;
  } else {
    return num % 10 + sum_digits(num / 10);
  }
}

// Function to find the product of the digits of a number
int product_digits(int num) {
  if (num == 0) {
    return 1;
  } else {
    return num % 10 * product_digits(num / 10);
  }
}

// Function to find the number of digits in a number
int num_digits(int num) {
  if (num == 0) {
    return 0;
  } else {
    return 1 + num_digits(num / 10);
  }
}

int main() {
  // Print a string in reverse order
  char str[] = "Hello world!";
  reverse_string(str);
  printf("\n");

  // Print a number in reverse order
  int num = 12345;
  reverse_number(num);
  printf("\n");

  // Compute the factorial of a number
  num = 5;
  printf("%d! = %d\n", num, factorial(num));

  // Compute the Fibonacci sequence
  num = 10;
  for (int i = 0; i < num; i++) {
    printf("%d ", fibonacci(i));
  }
  printf("\n");

  // Compute the greatest common divisor of two numbers
  int a = 12, b = 18;
  printf("GCD(%d, %d) = %d\n", a, b, gcd(a, b));

  // Compute the least common multiple of two numbers
  a = 6, b = 8;
  printf("LCM(%d, %d) = %d\n", a, b, lcm(a, b));

  // Check if a number is prime
  num = 17;
  printf("%d is %s\n", num, is_prime(num) ? "prime" : "not prime");

  // Find the sum of the digits of a number
  num = 12345;
  printf("Sum of digits of %d: %d\n", num, sum_digits(num));

  // Find the product of the digits of a number
  num = 12345;
  printf("Product of digits of %d: %d\n", num, product_digits(num));

  // Find the number of digits in a number
  num = 12345;
  printf("Number of digits in %d: %d\n", num, num_digits(num));

  return 0;
}