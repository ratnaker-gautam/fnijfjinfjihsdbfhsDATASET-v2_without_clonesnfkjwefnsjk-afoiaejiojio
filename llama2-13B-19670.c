//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAGIC_NUMBER 42

// Define a function to calculate the factorial of a given number
int factorial(int n) {
  if (n == 0) {
    return 1;
  } else {
    return n * factorial(n-1);
  }
}

// Define a function to calculate the sum of the digits of a given number
int sum_digits(int n) {
  int sum = 0;
  while (n != 0) {
    sum = (sum * 10) + (n % 10);
    n /= 10;
  }
  return sum;
}

// Define a function to calculate the difference between two given numbers
int difference(int a, int b) {
  return a - b;
}

// Define a function to calculate the product of two given numbers
int product(int a, int b) {
  return a * b;
}

// Define a function to calculate the quotient of two given numbers
int quotient(int a, int b) {
  return a / b;
}

// Define a function to calculate the remainder of dividing one number by another
int remainder(int a, int b) {
  return a % b;
}

int main() {
  // Initialize variables to play with
  int magic_number = MAGIC_NUMBER;
  int number1 = 12;
  int number2 = 23;
  int result1 = 0;
  int result2 = 0;

  // Do some math exercises!
  printf("Calculating factorial of %d...\n", number1);
  result1 = factorial(number1);
  printf("Factorial of %d is %d\n", number1, result1);

  printf("Calculating sum of digits of %d...\n", number2);
  result2 = sum_digits(number2);
  printf("Sum of digits of %d is %d\n", number2, result2);

  printf("Calculating difference of %d and %d...\n", number1, number2);
  result1 = difference(number1, number2);
  printf("Difference of %d and %d is %d\n", number1, number2, result1);

  printf("Calculating product of %d and %d...\n", number1, number2);
  result2 = product(number1, number2);
  printf("Product of %d and %d is %d\n", number1, number2, result2);

  printf("Calculating quotient of %d and %d...\n", number1, number2);
  result1 = quotient(number1, number2);
  printf("Quotient of %d and %d is %d\n", number1, number2, result1);

  printf("Calculating remainder of %d and %d...\n", number1, number2);
  result2 = remainder(number1, number2);
  printf("Remainder of %d and %d is %d\n", number1, number2, result2);

  // Print out some fun messages to keep things cheerful!
  printf("Woohoo! You just calculated some math stuff! :D\n");
  printf("Hope you had fun! 😄\n");
  printf("Time to go do some more math exercises! 📝\n");

  return 0;
}