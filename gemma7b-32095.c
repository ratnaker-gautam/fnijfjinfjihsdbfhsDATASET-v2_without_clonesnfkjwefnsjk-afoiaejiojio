//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
  char buffer[MAX_BUFFER_SIZE];
  int pos;
  double result;
  char operator;
} Calculator;

void init_calculator(Calculator *calc) {
  calc->pos = 0;
  calc->result = 0.0;
  calc->operator = '\0';
}

void add_number(Calculator *calc, double num) {
  if (calc->pos >= MAX_BUFFER_SIZE - 1) {
    return;
  }

  sprintf(calc->buffer + calc->pos, "%f", num);
  calc->pos++;
}

void set_operator(Calculator *calc, char op) {
  calc->operator = op;
}

double calculate(Calculator *calc) {
  switch (calc->operator) {
    case '+':
      return calc->result + atof(calc->buffer);
    case '-':
      return calc->result - atof(calc->buffer);
    case '*':
      return calc->result * atof(calc->buffer);
    case '/':
      return calc->result / atof(calc->buffer);
    default:
      return 0.0;
  }
}

int main() {
  Calculator calc;
  init_calculator(&calc);

  // Example usage
  add_number(&calc, 10.0);
  set_operator(&calc, '+');
  add_number(&calc, 20.0);
  set_operator(&calc, '=');
  double result = calculate(&calc);
  printf("The result is: %f\n", result);

  return 0;
}