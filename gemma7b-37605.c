//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

char buffer[MAX_BUFFER_SIZE];

void clear_buffer() {
  memset(buffer, 0, MAX_BUFFER_SIZE);
}

void append_to_buffer(char character) {
  int i = 0;
  for (; buffer[i] != '\0'; i++) {}
  buffer[i] = character;
}

double calculate_expression() {
  double result = 0.0;
  char operator = '\0';
  int i = 0;
  for (; buffer[i] != '\0'; i++) {
    if (isdigit(buffer[i])) {
      double number = atoi(buffer + i);
      if (operator == '+') {
        result += number;
      } else if (operator == '-') {
        result -= number;
      } else if (operator == '*') {
        result *= number;
      } else if (operator == '/') {
        if (number == 0) {
          return -1;
        }
        result /= number;
      } else if (operator == '^') {
        result = pow(number, result);
      }
    } else if (buffer[i] == ')') {
      operator = '\0';
    } else if (buffer[i] == '(') {
      operator = buffer[i];
    }
  }
  return result;
}

int main() {
  clear_buffer();
  append_to_buffer('5');
  append_to_buffer('2');
  append_to_buffer(')');
  append_to_buffer('1');
  append_to_buffer('+');
  append_to_buffer('3');
  append_to_buffer(')');
  append_to_buffer('=');

  double result = calculate_expression();

  if (result == -1) {
    printf("Error: division by zero is not allowed.\n");
  } else {
    printf("The result is: %.2lf\n", result);
  }

  return 0;
}