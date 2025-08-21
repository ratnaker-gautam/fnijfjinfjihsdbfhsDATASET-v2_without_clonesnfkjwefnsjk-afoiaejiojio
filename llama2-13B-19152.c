//LLAMA2-13B DATASET v1.0 Category: Recursive ; Style: active
#include <stdio.h>

// Declare a recursive function to calculate factorial
int factorial(int n) {
  if (n == 0) {
    return 1;
  } else {
    return n * factorial(n-1);
  }
}

// Declare a function to print a message
void print_message(char* message) {
  printf("%s\n", message);
}

int main() {
  // Call the factorial function with the argument 5
  int result = factorial(5);

  // Print a message to the console
  print_message("Calculating factorial of 5...");

  // Print the result of the factorial calculation
  printf("Factorial of 5 is: %d\n", result);

  // Call the factorial function with the argument 3
  result = factorial(3);

  // Print a message to the console
  print_message("Calculating factorial of 3...");

  // Print the result of the factorial calculation
  printf("Factorial of 3 is: %d\n", result);

  // Call the factorial function with the argument 2
  result = factorial(2);

  // Print a message to the console
  print_message("Calculating factorial of 2...");

  // Print the result of the factorial calculation
  printf("Factorial of 2 is: %d\n", result);

  // Call the factorial function with the argument 1
  result = factorial(1);

  // Print a message to the console
  print_message("Calculating factorial of 1...");

  // Print the result of the factorial calculation
  printf("Factorial of 1 is: %d\n", result);

  return 0;
}