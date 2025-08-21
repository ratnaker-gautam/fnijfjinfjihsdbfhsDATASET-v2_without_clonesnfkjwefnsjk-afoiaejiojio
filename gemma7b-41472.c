//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

char buffer[MAX_BUFFER_SIZE];
int buffer_position = 0;

void add_number(double number) {
  char number_string[256];
  sprintf(number_string, "%f", number);
  add_string(number_string);
}

void add_string(char *string) {
  if (buffer_position + strlen(string) >= MAX_BUFFER_SIZE) {
    return;
  }

  memcpy(buffer + buffer_position, string, strlen(string));
  buffer_position += strlen(string);
}

double calculate() {
  char operator;
  double operand1, operand2;

  operator = buffer[buffer_position - 1];
  operand1 = atof(buffer);
  operand2 = atof(buffer + buffer_position);

  switch (operator) {
    case '+':
      return operand1 + operand2;
    case '-':
      return operand1 - operand2;
    case '*':
      return operand1 * operand2;
    case '/':
      return operand1 / operand2;
    default:
      return 0;
  }
}

int main() {
  char input[MAX_BUFFER_SIZE];

  printf("Enter an expression: ");
  fgets(input, MAX_BUFFER_SIZE, stdin);

  add_string(input);

  double result = calculate();

  if (result != 0) {
    printf("Result: %.2lf\n", result);
  } else {
    printf("Error: Invalid expression.\n");
  }

  return 0;
}