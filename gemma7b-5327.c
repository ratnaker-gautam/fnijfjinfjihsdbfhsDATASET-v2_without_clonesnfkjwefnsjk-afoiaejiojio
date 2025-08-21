//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
  char buffer[MAX_BUFFER_SIZE];
  int pointer;
  double result;
  double operand1;
  double operand2;
  char operator;
} Calculator;

Calculator* createCalculator() {
  Calculator* calculator = (Calculator*)malloc(sizeof(Calculator));
  calculator->pointer = 0;
  calculator->result = 0.0;
  calculator->operand1 = 0.0;
  calculator->operand2 = 0.0;
  calculator->operator = '\0';
  return calculator;
}

void addNumber(Calculator* calculator, double number) {
  if (calculator->pointer >= MAX_BUFFER_SIZE - 1) {
    return;
  }
  calculator->buffer[calculator->pointer++] = (char)number;
}

void setOperator(Calculator* calculator, char operator) {
  calculator->operator = operator;
}

double calculate(Calculator* calculator) {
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
        return -1;
      }
      calculator->result = calculator->operand1 / calculator->operand2;
      break;
    default:
      return -1;
  }
  return calculator->result;
}

int main() {
  Calculator* calculator = createCalculator();
  addNumber(calculator, 10.0);
  addNumber(calculator, 20.0);
  setOperator(calculator, '+');
  addNumber(calculator, 30.0);
  setOperator(calculator, '-');
  addNumber(calculator, 40.0);
  setOperator(calculator, '*');
  addNumber(calculator, 50.0);
  setOperator(calculator, '/');
  addNumber(calculator, 60.0);
  double result = calculate(calculator);
  if (result != -1) {
    printf("The result is: %.2lf\n", result);
  } else {
    printf("Error: Invalid operation\n");
  }

  return 0;
}