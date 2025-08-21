//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BUFFER_SIZE 1024

char buffer[MAX_BUFFER_SIZE];
int buffer_head = 0;
int buffer_tail = 0;

void append_to_buffer(char character) {
  if (buffer_head - buffer_tail >= MAX_BUFFER_SIZE - 1) {
    return;
  }

  buffer[buffer_tail++] = character;
}

char read_from_buffer() {
  if (buffer_head == buffer_tail) {
    return '\0';
  }

  return buffer[buffer_head++];
}

int main() {
  char input[MAX_BUFFER_SIZE];
  char operator;
  double number;
  double result;

  printf("Enter an expression: ");
  fgets(input, MAX_BUFFER_SIZE, stdin);

  // Parse the input expression
  operator = read_from_buffer();
  number = atof(read_from_buffer());

  // Calculate the result
  switch (operator) {
    case '+':
      result = number + read_from_buffer();
      break;
    case '-':
      result = number - read_from_buffer();
      break;
    case '*':
      result = number * read_from_buffer();
      break;
    case '/':
      result = number / read_from_buffer();
      break;
    case '^':
      result = pow(number, read_from_buffer());
      break;
    default:
      printf("Invalid operator.\n");
      return 1;
  }

  // Display the result
  printf("The result is: %.2lf\n", result);

  return 0;
}