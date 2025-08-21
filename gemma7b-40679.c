//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
  char buffer[MAX_BUFFER_SIZE];
  int pos;
  int top;
  char operator;
  double result;
} Calculator;

void initializeCalculator(Calculator *calc) {
  calc->pos = 0;
  calc->top = -1;
  calc->operator = '\0';
  calc->result = 0.0;
}

void addNumberToBuffer(Calculator *calc, double number) {
  if (calc->top == MAX_BUFFER_SIZE - 1) {
    return;
  }
  calc->buffer[++calc->top] = (int)number;
}

void storeOperator(Calculator *calc, char operator) {
  calc->operator = operator;
}

double calculateResult(Calculator *calc) {
  double result = 0.0;
  switch (calc->operator) {
    case '+':
      result = calc->result + (double)calc->buffer[calc->top];
      break;
    case '-':
      result = calc->result - (double)calc->buffer[calc->top];
      break;
    case '*':
      result = calc->result * (double)calc->buffer[calc->top];
      break;
    case '/':
      result = calc->result / (double)calc->buffer[calc->top];
      break;
  }
  calc->result = result;
  return result;
}

int main() {
  Calculator calc;
  initializeCalculator(&calc);

  // Calculate 10 + 20 = 30
  addNumberToBuffer(&calc, 10.0);
  storeOperator(&calc, '+');
  addNumberToBuffer(&calc, 20.0);
  calculateResult(&calc);
  printf("The result is: %f\n", calc.result);

  // Calculate 20 - 10 = 10
  addNumberToBuffer(&calc, 20.0);
  storeOperator(&calc, '-');
  addNumberToBuffer(&calc, 10.0);
  calculateResult(&calc);
  printf("The result is: %f\n", calc.result);

  // Calculate 10 * 20 = 200
  addNumberToBuffer(&calc, 10.0);
  storeOperator(&calc, '*');
  addNumberToBuffer(&calc, 20.0);
  calculateResult(&calc);
  printf("The result is: %f\n", calc.result);

  // Calculate 20 / 10 = 2
  addNumberToBuffer(&calc, 20.0);
  storeOperator(&calc, '/');
  addNumberToBuffer(&calc, 10.0);
  calculateResult(&calc);
  printf("The result is: %f\n", calc.result);

  return 0;
}