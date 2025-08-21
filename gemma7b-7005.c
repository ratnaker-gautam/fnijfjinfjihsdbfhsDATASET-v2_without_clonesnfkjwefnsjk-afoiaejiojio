//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_HISTORY 10

int history[MAX_HISTORY] = {0};
int historyIndex = 0;

void addToHistory(char operation, double value) {
  history[historyIndex++] = operation + value;
  if (historyIndex >= MAX_HISTORY) {
    historyIndex = MAX_HISTORY - 1;
  }
}

double calculate(char operation, double num1, double num2) {
  switch (operation) {
    case '+':
      return num1 + num2;
    case '-':
      return num1 - num2;
    case '*':
      return num1 * num2;
    case '/':
      if (num2 == 0) {
        printf("Error: division by zero is not allowed.\n");
        return -1;
      }
      return num1 / num2;
    case '^':
      return pow(num1, num2);
    default:
      return -1;
  }
}

int main() {
  double num1, num2, result;
  char operation;

  printf("Welcome to the Scientific Calculator!\n");

  // Loop until the user enters 'q'
  while (1) {
    printf("Enter an operation (+, -, *, /, ^, q): ");
    scanf(" %c", &operation);

    if (operation == 'q') {
      break;
    }

    printf("Enter the first number: ");
    scanf(" %lf", &num1);

    printf("Enter the second number: ");
    scanf(" %lf", &num2);

    result = calculate(operation, num1, num2);

    if (result != -1) {
      printf("The result is: %.2lf\n", result);
      addToHistory(operation, result);
    }
  }

  printf("Thank you for using the Scientific Calculator!\n");

  return 0;
}