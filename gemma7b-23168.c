//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: all-encompassing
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
}

double calculate_expression() {
  char operator = '\0';
  double num1 = 0.0, num2 = 0.0, result = 0.0;

  for (int i = 0; buffer[i] != '\0'; i++) {
    switch (buffer[i]) {
      case '+':
        operator = '+';
        break;
      case '-':
        operator = '-';
        break;
      case '*':
        operator = '*';
        break;
      case '/':
        operator = '/';
        break;
      default:
        if (isdigit(buffer[i])) {
          num2 = num2 * 10 + buffer[i] - '0';
        } else if (operator) {
          switch (operator) {
            case '+':
              result = num1 + num2;
              break;
            case '-':
              result = num1 - num2;
              break;
            case '*':
              result = num1 * num2;
              break;
            case '/':
              result = num1 / num2;
              break;
          }
          num1 = result;
          clear_buffer();
        }
    }
  }

  return num1;
}

int main() {
  char input[MAX_BUFFER_SIZE];

  printf("Enter an expression: ");
  fgets(input, MAX_BUFFER_SIZE, stdin);

  clear_buffer();
  for (int i = 0; input[i] != '\0'; i++) {
    append_to_buffer(input[i]);
  }

  double result = calculate_expression();

  if (result != 0.0) {
    printf("The result is: %.2lf\n", result);
  } else {
    printf("Error: Invalid expression.\n");
  }

  return 0;
}