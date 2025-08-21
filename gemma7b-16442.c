//Gemma-7B DATASET v1.0 Category: Syntax parsing ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

int main() {
  char input[1024];
  int i = 0;
  int state = 0;
  int expr_start = -1;
  int operator_start = -1;

  printf("Enter C syntax: ");
  fgets(input, 1024, stdin);

  for (i = 0; input[i] != '\0'; i++) {
    switch (state) {
      case 0:
        if (input[i] == '{' || input[i] == '(' || input[i] == '[') {
          state = 1;
          expr_start = i;
        } else if (input[i] == ')') {
          state = 2;
          operator_start = expr_start;
        }
        break;
      case 1:
        if (input[i] == ')') {
          state = 2;
          operator_start = expr_start;
        } else if (input[i] == ',' || input[i] == ';') {
          state = 3;
          operator_start = expr_start;
        }
        break;
      case 2:
        if (input[i] == '}') {
          state = 0;
          printf("Expression: %s\n", input + expr_start);
          printf("Operator: %s\n", input + operator_start);
        }
        break;
      case 3:
        if (input[i] == '}') {
          state = 0;
          printf("Expression: %s\n", input + expr_start);
          printf("Operator: %s\n", input + operator_start);
        }
        break;
    }
  }

  return 0;
}