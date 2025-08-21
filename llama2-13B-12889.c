//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NUM 100
#define MAX_OPERATIONS 10

// Function to evaluate the expression
int evaluate(char* expression) {
  int num1, num2, res;
  char op;

  // Tokenize the expression
  char tokens[MAX_NUM][20];
  int i = 0;
  while (expression[i] != '\0') {
    if (expression[i] == ' ') {
      tokens[i][0] = '\0';
      i++;
    } else if (expression[i] == '+' || expression[i] == '-' || expression[i] == '*' || expression[i] == '/') {
      // Parse the token
      tokens[i][0] = expression[i];
      i++;
      while (expression[i] != '\0' && expression[i] != ' ' && expression[i] != tokens[i][0]) {
        tokens[i][1] = expression[i];
        i++;
      }
      tokens[i][1] = '\0';
    }
  }

  // Evaluate the expression
  num1 = atoi(tokens[0]);
  op = tokens[1][0];
  num2 = atoi(tokens[2]);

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
      res = 0;
      break;
  }

  return res;
}

int main() {
  int i, j, operations = 0;
  char expression[MAX_NUM];

  // Initialize the expression
  for (i = 0; i < MAX_NUM; i++) {
    expression[i] = ' ';
  }

  // Read input from the user
  printf("Enter an expression: ");
  fgets(expression, MAX_NUM, stdin);

  // Tokenize the expression
  for (i = 0; i < MAX_NUM; i++) {
    if (expression[i] == ' ' || expression[i] == '\n') {
      expression[i] = '\0';
      break;
    }
  }

  // Evaluate the expression
  for (j = 0; j < MAX_OPERATIONS; j++) {
    int res = evaluate(expression);
    printf("Result of operation %d: %d\n", j + 1, res);
    operations++;

    // Update the expression
    for (i = 0; i < MAX_NUM; i++) {
      if (expression[i] == ' ' || expression[i] == '\n') {
        expression[i] = '\0';
        break;
      }
    }

    // Read the next operation from the user
    printf("Enter the next operation (+, -, *, /): ");
    fgets(expression, MAX_NUM, stdin);
  }

  printf("You entered %d operations\n", operations);

  return 0;
}