//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAGIC_NUMBER 42

void math_magic(int num1, int num2, int op) {
  int result = 0;

  switch (op) {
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
    case '%':
      result = num1 % num2;
      break;
    case '^':
      result = pow(num1, num2);
      break;
    case '!':
      result = abs(num1);
      break;
    case '?':
      result = num1 / MAGIC_NUMBER;
      break;
    default:
      printf("Invalid operator\n");
      return;
  }

  printf("Result: %d\n", result);
}

int main() {
  int num1, num2;
  char op;

  printf("Welcome to Math Magic!\n");

  do {
    printf("Enter two numbers and an operator (+, -, *, /, % , ^, !, or ?): ");
    scanf("%d%c%d", &num1, &op, &num2);

    math_magic(num1, num2, op);

  } while (op != '?');

  return 0;
}