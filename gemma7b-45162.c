//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
  char buffer[MAX_BUFFER_SIZE];
  int position;
  float result;
  int state;
} Calculator;

void calculator_init(Calculator *calc) {
  calc->position = 0;
  calc->result = 0.0f;
  calc->state = 0;
  calc->buffer[0] = '\0';
}

void calculator_add(Calculator *calc, float num) {
  calc->buffer[calc->position++] = '+';
  calc->buffer[calc->position++] = num;
  calc->result += num;
  calc->state = 1;
}

void calculator_subtract(Calculator *calc, float num) {
  calc->buffer[calc->position++] = '-';
  calc->buffer[calc->position++] = num;
  calc->result -= num;
  calc->state = 1;
}

void calculator_multiply(Calculator *calc, float num) {
  calc->buffer[calc->position++] = '*';
  calc->buffer[calc->position++] = num;
  calc->result *= num;
  calc->state = 1;
}

void calculator_divide(Calculator *calc, float num) {
  calc->buffer[calc->position++] = '/';
  calc->buffer[calc->position++] = num;
  calc->result /= num;
  calc->state = 1;
}

void calculator_equal(Calculator *calc) {
  calc->buffer[calc->position++] = '=';
  calc->state = 2;
}

int main() {
  Calculator calc;
  calculator_init(&calc);

  float num1 = 10.0f;
  calculator_add(&calc, num1);

  float num2 = 5.0f;
  calculator_subtract(&calc, num2);

  float num3 = 2.0f;
  calculator_multiply(&calc, num3);

  calculator_equal(&calc);

  printf("The result is: %f\n", calc.result);

  return 0;
}