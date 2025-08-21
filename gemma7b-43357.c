//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 256

int main() {
  char buffer[MAX_BUFFER_SIZE];
  int i = 0;
  double result = 0;
  double num1 = 0;
  double num2 = 0;
  char operator = '\0';

  // Get the calculator input from the user
  printf("Enter an expression: ");
  fgets(buffer, MAX_BUFFER_SIZE, stdin);

  // Parse the input expression
  for (i = 0; buffer[i] != '\0'; i++) {
    // Check if the character is a number
    if (buffer[i] >= '0' && buffer[i] <= '9') {
      // Convert the character to a number
      num1 = num1 * 10 + buffer[i] - '0';
    }
    // Check if the character is an operator
    else if (buffer[i] == '+' || buffer[i] == '-' || buffer[i] == '*' || buffer[i] == '/') {
      // Store the operator
      operator = buffer[i];
      // Convert the first number to a double
      num2 = num1;
      // Reset num1 to 0
      num1 = 0;
    }
  }

  // Check if the input expression is valid
  if (operator == '\0' || num2 == 0) {
    printf("Error: invalid expression.\n");
  } else {
    // Perform the calculation
    switch (operator) {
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
    }

    // Display the result
    printf("The result is: %.2lf\n", result);
  }

  return 0;
}