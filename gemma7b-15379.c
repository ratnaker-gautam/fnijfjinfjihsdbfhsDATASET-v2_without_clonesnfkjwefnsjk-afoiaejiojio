//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

void reverse_string(char *str) {
  int i = 0;
  int j = MAX_BUFFER_SIZE - 1;
  char tmp;

  while (i < j) {
    tmp = str[i];
    str[i] = str[j];
    str[j] = tmp;
    i++;
    j--;
  }
}

int main() {
  char buffer[MAX_BUFFER_SIZE];
  int buffer_size = 0;
  char operator;
  float result;

  while (1) {
    printf("Enter an operator (+, -, *, /, %): ");
    operator = getchar();

    switch (operator) {
      case '+':
        buffer[buffer_size++] = '+';
        break;
      case '-':
        buffer[buffer_size++] = '-';
        break;
      case '*':
        buffer[buffer_size++] = '*';
        break;
      case '/':
        buffer[buffer_size++] = '/';
        break;
      case '%':
        buffer[buffer_size++] = '%';
        break;
      default:
        printf("Invalid operator.\n");
        break;
    }

    if (operator == '=') {
      reverse_string(buffer);
      printf("Enter the operands: ");
      scanf("%f %f", &result, &result);
      printf("The result is: %.2f\n", result);
    }
  }

  return 0;
}