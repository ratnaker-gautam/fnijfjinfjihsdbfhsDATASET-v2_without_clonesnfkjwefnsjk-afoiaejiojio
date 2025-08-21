//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: systematic
#include <stdio.h>
#include <math.h>

#define MAX_BUFFER_SIZE 1024

char buffer[MAX_BUFFER_SIZE];
int buffer_position = 0;

void clear_buffer() {
  buffer_position = 0;
  buffer[0] = '\0';
}

void add_to_buffer(char character) {
  if (buffer_position >= MAX_BUFFER_SIZE - 1) {
    return;
  }

  buffer[buffer_position++] = character;
  buffer[buffer_position] = '\0';
}

double calculate_expression() {
  char operator = buffer[0];
  double number1 = atof(buffer[1] - '0');
  double number2 = atof(buffer[2] - '0');

  switch (operator) {
    case '+':
      return number1 + number2;
    case '-':
      return number1 - number2;
    case '*':
      return number1 * number2;
    case '/':
      return number1 / number2;
    default:
      return 0;
  }
}

int main() {
  clear_buffer();
  add_to_buffer('5');
  add_to_buffer('+');
  add_to_buffer('3');
  add_to_buffer('=');
  add_to_buffer('2');

  double result = calculate_expression();
  printf("%f", result);

  return 0;
}