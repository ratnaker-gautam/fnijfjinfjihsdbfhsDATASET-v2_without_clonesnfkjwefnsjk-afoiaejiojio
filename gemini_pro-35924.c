//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_LINE_LENGTH 1024

int main() {
  char line[MAX_LINE_LENGTH];
  int num1, num2;
  char op;

  while (1) {
    printf("Enter an arithmetic expression (e.g., 1 + 2): ");
    fgets(line, MAX_LINE_LENGTH, stdin);

    if (strcmp(line, "exit\n") == 0) {
      break;
    }

    sscanf(line, "%d %c %d", &num1, &op, &num2);

    switch (op) {
      case '+':
        printf("%d + %d = %d\n", num1, num2, num1 + num2);
        break;
      case '-':
        printf("%d - %d = %d\n", num1, num2, num1 - num2);
        break;
      case '*':
        printf("%d * %d = %d\n", num1, num2, num1 * num2);
        break;
      case '/':
        if (num2 == 0) {
          printf("Error: division by zero\n");
        } else {
          printf("%d / %d = %.2f\n", num1, num2, (double)num1 / num2);
        }
        break;
      case '%':
        printf("%d %% %d = %d\n", num1, num2, num1 % num2);
        break;
      case '^':
        printf("%d ^ %d = %d\n", num1, num2, (int)pow(num1, num2));
        break;
      default:
        printf("Error: invalid operator\n");
        break;
    }
  }

  return 0;
}