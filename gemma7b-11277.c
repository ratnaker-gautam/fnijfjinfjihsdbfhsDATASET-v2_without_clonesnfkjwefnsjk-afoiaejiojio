//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

char buffer[MAX_BUFFER_SIZE];

void clear_buffer() {
  buffer[0] = '\0';
}

void append_to_buffer(char character) {
  int i = 0;
  for (; buffer[i] != '\0'; i++) {}
  buffer[i] = character;
  buffer[i + 1] = '\0';
}

char get_last_character() {
  return buffer[0];
}

double calculate_expression() {
  char operator = get_last_character();
  double operand1 = atof(buffer);
  double operand2 = atof(buffer + 1);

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
  append_to_buffer(5);
  append_to_buffer('+');
  append_to_buffer(10);
  append_to_buffer('=');

  double result = calculate_expression();

  printf("The result is: %.2lf\n", result);

  return 0;
}