//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
  char buffer[MAX_BUFFER_SIZE];
  int top;
  double result;
} Calculator;

Calculator* createCalculator() {
  Calculator* calculator = (Calculator*)malloc(sizeof(Calculator));
  calculator->top = -1;
  calculator->result = 0;
  return calculator;
}

void addNumber(Calculator* calculator, double number) {
  calculator->buffer[++calculator->top] = number;
}

double calculate(Calculator* calculator) {
  double result = 0;
  for (int i = 0; i <= calculator->top; i++) {
    double digit = calculator->buffer[i] - '0';
    result += digit * pow(10, calculator->top - i);
  }
  calculator->result = result;
  return result;
}

int main() {
  Calculator* calculator = createCalculator();

  // Calculate 123.45 + 6.78 = 130.23
  addNumber(calculator, 123.45);
  addNumber(calculator, 6.78);
  calculate(calculator);
  printf("The result is: %.2lf\n", calculator->result);

  // Calculate 7.22 * 3.14 = 2.23
  addNumber(calculator, 7.22);
  addNumber(calculator, 3.14);
  calculate(calculator);
  printf("The result is: %.2lf\n", calculator->result);

  return 0;
}