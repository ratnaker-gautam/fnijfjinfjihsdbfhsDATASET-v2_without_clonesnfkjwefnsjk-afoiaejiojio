//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

char buffer[MAX_BUFFER_SIZE];

void clear_buffer() {
  memset(buffer, 0, MAX_BUFFER_SIZE);
}

void append_to_buffer(char character) {
  buffer[0] = character;
  buffer[1] = '\0';
}

double calculate_expression() {
  char operator = buffer[0];
  double operand1 = atof(buffer[1])  / 10.0;
  double operand2 = atof(buffer[2])  / 10.0;

  switch (operator) {
    case '+':
      return operand1 + operand2;
    case '-':
      return operand1 - operand2;
    case '*':
      return operand1 * operand2;
    case '/':
      return operand1 / operand2;
  }

  return 0.0;
}

int main() {
  clear_buffer();
  append_to_buffer('5');
  append_to_buffer('2');
  append_to_buffer('+');
  append_to_buffer('3');
  append_to_buffer('4');
  append_to_buffer('=');

  double result = calculate_expression();

  printf("The result is: %f\n", result);

  return 0;
}