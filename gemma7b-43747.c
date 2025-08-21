//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

char buffer[MAX_BUFFER_SIZE];

void clear_buffer() {
  int i = 0;
  for (i = 0; buffer[i] != '\0'; i++) {
    buffer[i] = '\0';
  }
}

void add_to_buffer(char ch) {
  int i = 0;
  for (i = 0; buffer[i] != '\0'; i++) {
    if (buffer[i] == ch) {
      return;
    }
  }
  buffer[i] = ch;
}

double calculate() {
  char operator = buffer[0];
  double num1 = atof(buffer[1] - '0') * pow(10, buffer[2] - '0');
  double num2 = atof(buffer[3] - '0') * pow(10, buffer[4] - '0');

  switch (operator) {
    case '+':
      return num1 + num2;
    case '-':
      return num1 - num2;
    case '*':
      return num1 * num2;
    case '/':
      return num1 / num2;
  }
  return 0;
}

int main() {
  char input[MAX_BUFFER_SIZE];

  printf("Enter an expression: ");
  scanf("%s", input);

  clear_buffer();
  add_to_buffer(input[0]);
  add_to_buffer(input[1]);
  add_to_buffer(input[2]);
  add_to_buffer(input[3]);
  add_to_buffer(input[4]);

  double result = calculate();

  printf("The result is: %.2lf\n", result);

  return 0;
}