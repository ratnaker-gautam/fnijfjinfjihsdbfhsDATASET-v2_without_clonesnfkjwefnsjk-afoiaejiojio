//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 256

int main() {
  char buffer[MAX_BUFFER_SIZE];
  int i = 0;
  char operator;
  double num1, num2;
  double result;

  printf("Enter an expression: ");

  // Loop to read the expression character by character
  while (buffer[i] = getchar() != '\n') {
    i++;
  }

  // Terminate the string
  buffer[i] = '\0';

  // Parse the expression
  operator = buffer[0];
  num1 = atof(buffer + 1);
  num2 = atof(buffer + i - 1);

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
      if (num2 == 0) {
        printf("Error: division by zero\n");
      } else {
        result = num1 / num2;
      }
      break;
  }

  // Print the result
  printf("The result is: %.2lf\n", result);

  return 0;
}