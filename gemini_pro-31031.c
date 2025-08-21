//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: lively
#include <stdio.h>

// Function to calculate the factorial of a number
int factorial(int num) {
  if (num == 0) {
    return 1;
  } else {
    return num * factorial(num - 1);
  }
}

// Function to check if a number is prime
int is_prime(int num) {
  if (num <= 1) {
    return 0;
  }
  for (int i = 2; i <= num / 2; i++) {
    if (num % i == 0) {
      return 0;
    }
  }
  return 1;
}

// Function to find the sum of the digits of a number
int sum_of_digits(int num) {
  if (num == 0) {
    return 0;
  } else {
    return num % 10 + sum_of_digits(num / 10);
  }
}

// Function to find the reverse of a number
int reverse_number(int num) {
  int reversed = 0;
  while (num != 0) {
    reversed = reversed * 10 + num % 10;
    num /= 10;
  }
  return reversed;
}

// Function to print a pyramid of numbers
void print_pyramid(int n) {
  for (int i = 1; i <= n; i++) {
    for (int j = 1; j <= n - i; j++) {
      printf(" ");
    }
    for (int k = 1; k <= 2 * i - 1; k++) {
      printf("%d", i);
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Calculate the factorial of a number
  int num1 = 5;
  int factorial1 = factorial(num1);
  printf("The factorial of %d is %d\n", num1, factorial1);

  // Check if a number is prime
  int num2 = 13;
  int is_prime1 = is_prime(num2);
  printf("%d is %s\n", num2, is_prime1 ? "a prime number" : "not a prime number");

  // Find the sum of the digits of a number
  int num3 = 12345;
  int sum_of_digits1 = sum_of_digits(num3);
  printf("The sum of the digits of %d is %d\n", num3, sum_of_digits1);

  // Find the reverse of a number
  int num4 = 12345;
  int reverse_number1 = reverse_number(num4);
  printf("The reverse of %d is %d\n", num4, reverse_number1);

  // Print a pyramid of numbers
  int n = 5;
  print_pyramid(n);

  return 0;
}