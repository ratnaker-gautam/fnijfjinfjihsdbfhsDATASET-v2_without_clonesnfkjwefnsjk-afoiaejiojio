//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
  char buffer[MAX_BUFFER_SIZE];
  int pos;
  double result;
  double operand;
  char operator;
} Calculator;

void init_calculator(Calculator *calc) {
  calc->pos = 0;
  calc->result = 0.0;
  calc->operand = 0.0;
  calc->operator = '\0';
}

void add_number(Calculator *calc, double num) {
  sprintf(calc->buffer + calc->pos, "%lf", num);
  calc->pos += strlen(calc->buffer + calc->pos) + 1;
  calc->operand = num;
}

void set_operator(Calculator *calc, char op) {
  calc->operator = op;
}

double calculate(Calculator *calc) {
  switch (calc->operator) {
    case '+':
      calc->result = calc->operand + calc->result;
      break;
    case '-':
      calc->result = calc->result - calc->operand;
      break;
    case '*':
      calc->result = calc->result * calc->operand;
      break;
    case '/':
      if (calc->operand == 0) {
        return -1;
      }
      calc->result = calc->result / calc->operand;
      break;
  }
  return calc->result;
}

int main() {
  Calculator calc;
  init_calculator(&calc);

  // Calculate 5 + 3 = 8
  add_number(&calc, 5.0);
  set_operator(&calc, '+');
  add_number(&calc, 3.0);
  calculate(&calc);
  printf("%lf\n", calc.result);

  // Calculate 8 - 2 = 6
  add_number(&calc, 8.0);
  set_operator(&calc, '-');
  add_number(&calc, 2.0);
  calculate(&calc);
  printf("%lf\n", calc.result);

  // Calculate 6 * 2 = 12
  add_number(&calc, 6.0);
  set_operator(&calc, '*');
  add_number(&calc, 2.0);
  calculate(&calc);
  printf("%lf\n", calc.result);

  // Calculate 12 / 4 = 3
  add_number(&calc, 12.0);
  set_operator(&calc, '/');
  add_number(&calc, 4.0);
  calculate(&calc);
  printf("%lf\n", calc.result);

  return 0;
}