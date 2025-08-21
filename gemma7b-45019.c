//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BUFFER_SIZE 255

typedef struct Calculator {
  char buffer[MAX_BUFFER_SIZE];
  int cursor;
  double result;
} Calculator;

Calculator calculator = {
  .buffer = "0",
  .cursor = 0,
  .result = 0
};

void display_calculator(Calculator *calc) {
  printf("%s %c %lf\n", calc->buffer, calc->cursor, calc->result);
}

void clear_calculator(Calculator *calc) {
  calc->buffer[0] = '0';
  calc->cursor = 0;
  calc->result = 0;
}

void add_number(Calculator *calc, int num) {
  int i = calc->cursor;
  calc->buffer[i] = num + '0';
  calc->cursor++;
}

void operate(Calculator *calc, char operator) {
  double operand = 0;
  switch (operator) {
    case '+':
      operand = atof(calc->buffer);
      calc->result += operand;
      break;
    case '-':
      operand = atof(calc->buffer);
      calc->result -= operand;
      break;
    case '*':
      operand = atof(calc->buffer);
      calc->result *= operand;
      break;
    case '/':
      operand = atof(calc->buffer);
      calc->result /= operand;
      break;
    default:
      break;
  }
  clear_calculator(calc);
}

int main() {
  display_calculator(&calculator);
  add_number(&calculator, 5);
  add_number(&calculator, 2);
  operate(&calculator, '+');
  add_number(&calculator, 3);
  operate(&calculator, '-');
  add_number(&calculator, 8);
  operate(&calculator, '*');
  add_number(&calculator, 4);
  operate(&calculator, '/');
  display_calculator(&calculator);

  return 0;
}