//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 256

typedef struct Calculator {
  int state;
  double accumulator;
  double operand;
  char buffer[MAX_BUFFER_SIZE];
  int bufferIndex;
  char operator;
} Calculator;

Calculator* calculator_new() {
  Calculator* calc = (Calculator*)malloc(sizeof(Calculator));
  calc->state = 0;
  calc->accumulator = 0.0;
  calc->operand = 0.0;
  calc->bufferIndex = 0;
  return calc;
}

void calculator_free(Calculator* calc) {
  free(calc);
}

void calculator_clear(Calculator* calc) {
  calc->state = 0;
  calc->accumulator = 0.0;
  calc->operand = 0.0;
  calc->bufferIndex = 0;
}

double calculator_get_accumulator(Calculator* calc) {
  return calc->accumulator;
}

void calculator_set_accumulator(Calculator* calc, double value) {
  calc->accumulator = value;
}

double calculator_get_operand(Calculator* calc) {
  return calc->operand;
}

void calculator_set_operand(Calculator* calc, double value) {
  calc->operand = value;
}

void calculator_append_number(Calculator* calc, int number) {
  char number_str[11];
  sprintf(number_str, "%d", number);
  calculator_append_string(calc, number_str);
}

void calculator_append_operator(Calculator* calc, char operator) {
  calc->operator = operator;
}

void calculator_append_string(Calculator* calc, char* str) {
  int i = 0;
  while (str[i] != '\0') {
    calculator_append_number(calc, str[i] - '0');
    i++;
  }
}

int calculator_execute(Calculator* calc) {
  switch (calc->operator) {
    case '+':
      calc->accumulator += calc->operand;
      break;
    case '-':
      calc->accumulator -= calc->operand;
      break;
    case '*':
      calc->accumulator *= calc->operand;
      break;
    case '/':
      if (calc->operand == 0) {
        return 1;
      }
      calc->accumulator /= calc->operand;
      break;
    default:
      return 1;
  }

  return 0;
}

int main() {
  Calculator* calc = calculator_new();
  calculator_append_string(calc, "5");
  calculator_append_operator(calc, '+');
  calculator_append_string(calc, "10");
  calculator_append_operator(calc, '=');
  calculator_execute(calc);

  printf("The result is: %.2lf", calculator_get_accumulator(calc));

  calculator_free(calc);

  return 0;
}