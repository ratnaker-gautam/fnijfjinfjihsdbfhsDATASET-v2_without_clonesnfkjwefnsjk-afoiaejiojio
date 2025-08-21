//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_HISTORY 10

typedef struct HistoryEntry {
  char operation;
  double operand1;
  double operand2;
  double result;
} HistoryEntry;

HistoryEntry history[MAX_HISTORY];
int historyIndex = 0;

void addToHistory(char operation, double operand1, double operand2, double result) {
  history[historyIndex].operation = operation;
  history[historyIndex].operand1 = operand1;
  history[historyIndex].operand2 = operand2;
  history[historyIndex].result = result;
  historyIndex++;

  if (historyIndex >= MAX_HISTORY) {
    historyIndex = MAX_HISTORY - 1;
  }
}

double calculate(char operation, double operand1, double operand2) {
  switch (operation) {
    case '+':
      return operand1 + operand2;
    case '-':
      return operand1 - operand2;
    case '*':
      return operand1 * operand2;
    case '/':
      return operand1 / operand2;
    case '^':
      return pow(operand1, operand2);
    default:
      return 0;
  }
}

int main() {
  char operation;
  double operand1, operand2, result;

  printf("Enter an operation (+, -, *, /, ^): ");
  scanf("%c", &operation);

  printf("Enter the first operand: ");
  scanf("%lf", &operand1);

  printf("Enter the second operand: ");
  scanf("%lf", &operand2);

  result = calculate(operation, operand1, operand2);

  addToHistory(operation, operand1, operand2, result);

  printf("The result is: %.2lf\n", result);

  return 0;
}