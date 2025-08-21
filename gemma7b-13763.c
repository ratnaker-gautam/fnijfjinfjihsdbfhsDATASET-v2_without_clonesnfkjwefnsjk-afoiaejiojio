//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HISTORY_SIZE 10

typedef struct CalculatorState {
  char history[MAX_HISTORY_SIZE][1024];
  int historyIndex;
  double currentNumber;
  char operator;
} CalculatorState;

CalculatorState state;

void addToHistory(char *expression) {
  if (state.historyIndex >= MAX_HISTORY_SIZE) {
    state.historyIndex = 0;
  }
  strcpy(state.history[state.historyIndex++], expression);
}

double calculateExpression(char *expression) {
  double result = 0.0;
  char *token = strtok(expression, " ");
  while (token) {
    double number = atof(token);
    switch (state.operator) {
      case '+':
        result += number;
        break;
      case '-':
        result -= number;
        break;
      case '*':
        result *= number;
        break;
      case '/':
        if (number == 0) {
          return -1;
        }
        result /= number;
        break;
      default:
        return -1;
    }
    token = strtok(NULL, " ");
  }
  return result;
}

int main() {
  char input[1024];

  printf("Enter an expression: ");
  fgets(input, 1024, stdin);

  addToHistory(input);

  double result = calculateExpression(input);

  if (result == -1) {
    printf("Error: Invalid expression\n");
  } else {
    printf("Result: %.2lf\n", result);
  }

  return 0;
}