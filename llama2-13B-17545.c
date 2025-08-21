//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_OPERANDS 10
#define MAX_EXPRESSIONS 100

// Function to evaluate an expression
int evaluate(char *expression) {
  int num1, num2, res;
  char op;

  // Parse the expression
  sscanf(expression, "%d%c%d", &num1, &op, &num2);

  // Perform the operation
  switch (op) {
    case '+':
      res = num1 + num2;
      break;
    case '-':
      res = num1 - num2;
      break;
    case '*':
      res = num1 * num2;
      break;
    case '/':
      res = num1 / num2;
      break;
    default:
      res = -1;
      break;
  }

  return res;
}

int main() {
  char expression[100];
  int i, j;

  // Initialize the operands and expressions
  int operands[MAX_OPERANDS] = {0};
  char expressions[MAX_EXPRESSIONS][100];

  // Generate random expressions and operands
  for (i = 0; i < MAX_OPERANDS; i++) {
    operands[i] = rand() % 10;
  }

  for (j = 0; j < MAX_EXPRESSIONS; j++) {
    // Generate a random expression
    expressions[j][0] = '+';
    expressions[j][1] = ' ';
    for (int k = 2; k < 100; k++) {
      expressions[j][k] = '0' + (rand() % 10);
    }
    expressions[j][100] = '\0';
  }

  // Evaluate each expression and print the result
  for (j = 0; j < MAX_EXPRESSIONS; j++) {
    printf("Expression %d: %s = %d\n", j, expressions[j], evaluate(expressions[j]));
  }

  return 0;
}