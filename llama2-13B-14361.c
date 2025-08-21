//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INTEGER 1000000
#define MAX_DECIMAL 100000

// Function to calculate the greatest common divisor of two integers
int gcd(int a, int b) {
  if (a == 0) {
    return b;
  } else if (b == 0) {
    return a;
  } else {
    return gcd(b, a % b);
  }
}

// Function to calculate the least common multiple of two integers
int lcm(int a, int b) {
  return a * b / gcd(a, b);
}

// Function to calculate the arithmetic mean of two integers
int mean(int a, int b) {
  return (a + b) / 2;
}

// Function to calculate the harmonic mean of two integers
int harmonicMean(int a, int b) {
  return 2 * (a * b) / (a + b);
}

int main() {
  int num1, num2, result;
  char op;

  // Get the first number from the user
  printf("Enter the first number: ");
  scanf("%d", &num1);

  // Get the second number from the user
  printf("Enter the second number: ");
  scanf("%d", &num2);

  // Get the operation from the user (++, +, -, /, \*)
  printf("Enter the operation (+, -, *, /, or ^): ");
  scanf(" %c", &op);

  // Perform the operation
  switch (op) {
    case '+':
      result = num1 + num2;
      break;
    case '-':
      result = num1 - num2;
      break;
    case '*':
      result = num1 * num2;
      break;
    case '/':
      result = num1 / num2;
      break;
    case '^':
      result = pow(num1, num2);
      break;
    default:
      printf("Invalid operation\n");
      return 1;
  }

  // Print the result
  printf("Result: %d\n", result);

  return 0;
}