//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: secure
// scientific_calculator.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define constants
#define MAX_INPUT_LENGTH 100
#define MAX_EXPRESSION_LENGTH 1000
#define MAX_ARG_COUNT 10

// Define data structures
typedef struct {
  char *expression;
  char *arguments[MAX_ARG_COUNT];
  int arg_count;
} expression_t;

// Define functions
int parse_expression(char *input, expression_t *expression);
double evaluate_expression(expression_t *expression);

int main() {
  // Initialize variables
  char input[MAX_INPUT_LENGTH];
  expression_t expression;
  int ret;

  // Read input
  printf("Enter an expression: ");
  fgets(input, MAX_INPUT_LENGTH, stdin);

  // Parse input
  ret = parse_expression(input, &expression);
  if (ret != 0) {
    printf("Error parsing expression.\n");
    return 1;
  }

  // Evaluate expression
  double result = evaluate_expression(&expression);

  // Print result
  printf("Result: %f\n", result);

  return 0;
}

int parse_expression(char *input, expression_t *expression) {
  // Initialize variables
  char *token;
  char *delim = " ";
  int i = 0;

  // Split input into tokens
  token = strtok(input, delim);
  while (token != NULL) {
    expression->arguments[i] = token;
    i++;
    token = strtok(NULL, delim);
  }
  expression->arg_count = i;

  // Check if expression is valid
  if (expression->arg_count < 3) {
    return -1;
  }

  return 0;
}

double evaluate_expression(expression_t *expression) {
  // Initialize variables
  double result = 0;
  double arg1 = atof(expression->arguments[0]);
  double arg2 = atof(expression->arguments[2]);

  // Evaluate expression
  if (strcmp(expression->arguments[1], "+") == 0) {
    result = arg1 + arg2;
  } else if (strcmp(expression->arguments[1], "-") == 0) {
    result = arg1 - arg2;
  } else if (strcmp(expression->arguments[1], "*") == 0) {
    result = arg1 * arg2;
  } else if (strcmp(expression->arguments[1], "/") == 0) {
    result = arg1 / arg2;
  } else {
    return -1;
  }

  return result;
}