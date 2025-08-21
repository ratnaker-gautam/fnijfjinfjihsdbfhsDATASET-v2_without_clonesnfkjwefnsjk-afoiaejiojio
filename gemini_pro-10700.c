//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the maximum number of digits in a number
#define MAX_DIGITS 100

// Define the maximum number of operands in an expression
#define MAX_OPERANDS 100

// Define the supported operators
#define ADD '+'
#define SUBTRACT '-'
#define MULTIPLY '*'
#define DIVIDE '/'
#define MODULUS '%'
#define POWER '^'

// Define the precedence of the operators
#define PRECEDENCE_ADD_SUBTRACT 1
#define PRECEDENCE_MULTIPLY_DIVIDE 2
#define PRECEDENCE_POWER 3

// Define the function to evaluate an expression
double evaluate(char *expression) {
  // Create a stack to store the operands and operators
  double stack[MAX_OPERANDS];
  int top = -1;

  // Tokenize the expression
  char *token = strtok(expression, " ");
  while (token != NULL) {
    // Check if the token is an operand
    if (isdigit(*token)) {
      // Push the operand onto the stack
      stack[++top] = atof(token);
    } else {
      // Check if the token is an operator
      switch (*token) {
        case ADD:
          // Pop the top two operands from the stack
          double operand2 = stack[top--];
          double operand1 = stack[top--];

          // Perform the addition operation
          stack[++top] = operand1 + operand2;
          break;

        case SUBTRACT:
          // Pop the top two operands from the stack
          operand2 = stack[top--];
          operand1 = stack[top--];

          // Perform the subtraction operation
          stack[++top] = operand1 - operand2;
          break;

        case MULTIPLY:
          // Pop the top two operands from the stack
          operand2 = stack[top--];
          operand1 = stack[top--];

          // Perform the multiplication operation
          stack[++top] = operand1 * operand2;
          break;

        case DIVIDE:
          // Pop the top two operands from the stack
          operand2 = stack[top--];
          operand1 = stack[top--];

          // Perform the division operation
          stack[++top] = operand1 / operand2;
          break;

        case MODULUS:
          // Pop the top two operands from the stack
          operand2 = stack[top--];
          operand1 = stack[top--];

          // Perform the modulus operation
          stack[++top] = (int) operand1 % (int) operand2;
          break;

        case POWER:
          // Pop the top two operands from the stack
          operand2 = stack[top--];
          operand1 = stack[top--];

          // Perform the power operation
          stack[++top] = pow(operand1, operand2);
          break;

        default:
          // Invalid operator
          printf("Invalid operator: %c\n", *token);
          exit(1);
      }
    }

    // Get the next token
    token = strtok(NULL, " ");
  }

  // Pop the result from the stack
  return stack[top];
}

// Define the main function
int main() {
  // Get the expression from the user
  char expression[MAX_DIGITS];
  printf("Enter an expression: ");
  scanf("%s", expression);

  // Evaluate the expression
  double result = evaluate(expression);

  // Print the result
  printf("Result: %f\n", result);

  return 0;
}