//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
  char buffer[MAX_BUFFER_SIZE];
  int pos;
  double result;
  int state;
} Calculator;

void calculator_init(Calculator *calc) {
  calc->pos = 0;
  calc->result = 0.0;
  calc->state = 0;
}

void calculator_add(Calculator *calc, double num) {
  calc->buffer[calc->pos++] = num;
  calc->result += num;
  calc->state = 1;
}

void calculator_subtract(Calculator *calc, double num) {
  calc->buffer[calc->pos++] = num;
  calc->result -= num;
  calc->state = 1;
}

void calculator_multiply(Calculator *calc, double num) {
  calc->buffer[calc->pos++] = num;
  calc->result *= num;
  calc->state = 1;
}

void calculator_divide(Calculator *calc, double num) {
  if (num == 0) {
    printf("Error: division by zero is not allowed\n");
    return;
  }
  calc->buffer[calc->pos++] = num;
  calc->result /= num;
  calc->state = 1;
}

double calculator_get_result(Calculator *calc) {
  return calc->result;
}

int main() {
  Calculator calc;
  calculator_init(&calc);

  // Example usage
  calculator_add(&calc, 10.0);
  calculator_multiply(&calc, 2.0);
  calculator_subtract(&calc, 5.0);
  calculator_divide(&calc, 3.0);

  // Get the result
  double result = calculator_get_result(&calc);

  // Print the result
  printf("The result is: %.2lf\n", result);

  return 0;
}