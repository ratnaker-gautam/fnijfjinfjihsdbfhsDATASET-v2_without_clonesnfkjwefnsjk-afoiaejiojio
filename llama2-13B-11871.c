//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a function to calculate the factorial of a given number
int factorial(int n) {
  if (n == 0) {
    return 1;
  } else {
    return n * factorial(n-1);
  }
}

// Define a function to calculate the sum of the first n positive integers
int sum_first_n(int n) {
  int sum = 0;
  for (int i = 1; i <= n; i++) {
    sum += i;
  }
  return sum;
}

// Define a function to calculate the product of the first n positive integers
int product_first_n(int n) {
  int product = 1;
  for (int i = 1; i <= n; i++) {
    product *= i;
  }
  return product;
}

int main() {
  srand(time(NULL)); // seed the random number generator

  // Generate a random integer between 1 and 10
  int random_num = rand() % 10 + 1;

  // Calculate the factorial of the random number
  int factorial_result = factorial(random_num);

  // Calculate the sum of the first n positive integers
  int sum_result = sum_first_n(random_num);

  // Calculate the product of the first n positive integers
  int product_result = product_first_n(random_num);

  // Print the results
  printf("Factorial of %d is %d\n", random_num, factorial_result);
  printf("Sum of first %d positive integers is %d\n", random_num, sum_result);
  printf("Product of first %d positive integers is %d\n", random_num, product_result);

  return 0;
}