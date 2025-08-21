//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

char buffer[MAX_BUFFER_SIZE];
int buffer_position = 0;
double result = 0.0;

void clear_buffer() {
  buffer_position = 0;
  result = 0.0;
}

void add_to_buffer(char character) {
  if (buffer_position >= MAX_BUFFER_SIZE - 1) {
    return;
  }

  buffer[buffer_position++] = character;
}

double evaluate_expression() {
  char *expression = buffer;
  double value = strtol(expression, NULL, 10);

  switch (*expression) {
    case '+':
      value = evaluate_expression() + value;
      break;
    case '-':
      value = evaluate_expression() - value;
      break;
    case '*':
      value = evaluate_expression() * value;
      break;
    case '/':
      if (value == 0) {
        return 0;
      }
      value = evaluate_expression() / value;
      break;
    default:
      break;
  }

  return value;
}

int main() {
  clear_buffer();
  add_to_buffer('5');
  add_to_buffer('+');
  add_to_buffer('2');
  add_to_buffer('=');

  result = evaluate_expression();

  printf("The result is: %.2lf", result);

  return 0;
}