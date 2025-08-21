//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 256

typedef struct Calculator {
  double operand1;
  double operand2;
  char operator;
  double result;
} Calculator;

int main() {
  Calculator calc;
  char buffer[MAX_BUFFER_SIZE];
  int i = 0;
  char operator;

  calc.operand1 = 0.0;
  calc.operand2 = 0.0;
  calc.operator = '\0';
  calc.result = 0.0;

  printf("Enter an expression: ");

  // Get the expression from the user
  while (1) {
    char ch = fgetc(stdin);

    // If the user has entered an operator, store it and break
    if (ch == '+' || ch == '-' || ch == '*' || ch == '/') {
      calc.operator = ch;
      break;
    }

    // If the user has entered a number, add it to the operand
    else if (ch >= '0' && ch <= '9') {
      buffer[i++] = ch;
    }

    // If the user has entered a special character, ignore it
    else {
      continue;
    }
  }

  // Calculate the result of the expression
  switch (calc.operator) {
    case '+':
      calc.result = calc.operand1 + calc.operand2;
      break;
    case '-':
      calc.result = calc.operand1 - calc.operand2;
      break;
    case '*':
      calc.result = calc.operand1 * calc.operand2;
      break;
    case '/':
      if (calc.operand2 == 0) {
        printf("Error: division by zero is not allowed");
      } else {
        calc.result = calc.operand1 / calc.operand2;
      }
      break;
  }

  // Print the result of the expression
  printf("The result of the expression is: %.2lf", calc.result);

  return 0;
}