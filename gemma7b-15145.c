//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: curious
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 256

int main() {
  char buffer[MAX_BUFFER_SIZE] = "";
  char operator = '\0';
  double num1 = 0.0, num2 = 0.0;

  printf("Enter an expression: ");

  // Get the user input and store it in the buffer
  int i = 0;
  while (buffer[i] = getchar() != '\n') {
    i++;
    if (i == MAX_BUFFER_SIZE - 1) {
      printf("Error: input too long\n");
      exit(1);
    }
  }

  // Identify the operator and store it
  for (i = 0; buffer[i] != '\0'; i++) {
    if (buffer[i] == '+' || buffer[i] == '-' || buffer[i] == '*' || buffer[i] == '/') {
      operator = buffer[i];
    }
  }

  // Get the first number
  num1 = atof(buffer);

  // Get the second number
  num2 = atof(buffer + i + 1);

  // Perform the calculation
  double result = 0.0;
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
        exit(1);
      }
      result = num1 / num2;
      break;
  }

  // Print the result
  printf("The result is: %.2lf\n", result);

  return 0;
}