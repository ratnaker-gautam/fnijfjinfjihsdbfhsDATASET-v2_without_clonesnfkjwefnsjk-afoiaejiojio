//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
  double operand1;
  double operand2;
  char operator;
  double result;
} Calculator;

void calculate(Calculator *calculator) {
  switch (calculator->operator) {
    case '+':
      calculator->result = calculator->operand1 + calculator->operand2;
      break;
    case '-':
      calculator->result = calculator->operand1 - calculator->operand2;
      break;
    case '*':
      calculator->result = calculator->operand1 * calculator->operand2;
      break;
    case '/':
      if (calculator->operand2 == 0) {
        printf("Error: division by zero is not allowed.\n");
        return;
      }
      calculator->result = calculator->operand1 / calculator->operand2;
      break;
  }
}

int main() {
  char buffer[MAX_BUFFER_SIZE];
  Calculator calculator;

  printf("Enter an expression: ");
  fgets(buffer, MAX_BUFFER_SIZE, stdin);

  // Parse the expression and initialize the calculator
  calculator.operand1 = atof(buffer);
  calculator.operand2 = 0;
  calculator.operator = '\0';
  calculator.result = 0;

  // Calculate the result
  calculate(&calculator);

  // Print the result
  if (calculator.result != 0) {
    printf("The result is: %.2lf\n", calculator.result);
  } else {
    printf("Error: invalid expression.\n");
  }

  return 0;
}