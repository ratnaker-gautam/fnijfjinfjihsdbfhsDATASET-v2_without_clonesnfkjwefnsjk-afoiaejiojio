//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void calculate(char **arr, int n) {
  int i, j, result = 0, operand1 = 0, operand2 = 0;
  char operator;

  for (i = 0; i < n; i++) {
    if (arr[i] >= 'a' && arr[i] <= 'z') {
      operator = arr[i];
    } else if (arr[i] >= '0' && arr[i] <= '9') {
      operand2 = operand2 * 10 + arr[i] - '0';
    } else if (operator) {
      operand1 = operand1 * 10 + arr[i] - '0';
      switch (operator) {
        case '+':
          result = operand1 + operand2;
          break;
        case '-':
          result = operand1 - operand2;
          break;
        case '*':
          result = operand1 * operand2;
          break;
        case '/':
          if (operand2 == 0) {
            printf("Cannot divide by 0.\n");
            return;
          }
          result = operand1 / operand2;
          break;
      }
      operand1 = result;
      operand2 = 0;
    }
  }

  printf("The result is: %d\n", result);
}

int main() {
  char **arr = (char **)malloc(10 * sizeof(char *));
  int n = 0;

  printf("Enter your calculator expression: ");
  getline(arr, &n, stdin);

  calculate(arr, n);

  free(arr);

  return 0;
}