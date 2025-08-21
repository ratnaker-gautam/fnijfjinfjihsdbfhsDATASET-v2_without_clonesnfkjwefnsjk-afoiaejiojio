//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_STACK_SIZE 100

typedef struct {
  double value;
  char operator;
} StackItem;

StackItem stack[MAX_STACK_SIZE];
int stack_top = -1;

void push(double value, char operator) {
  if (stack_top == MAX_STACK_SIZE - 1) {
    printf("Error: stack overflow\n");
    exit(1);
  }

  stack[++stack_top].value = value;
  stack[stack_top].operator = operator;
}

double pop() {
  if (stack_top == -1) {
    printf("Error: stack underflow\n");
    exit(1);
  }

  return stack[stack_top--].value;
}

int main() {
  char input[100];
  double num1, num2;
  char op;

  printf("Enter a mathematical expression: ");
  gets(input);

  for (int i = 0; input[i] != '\0'; i++) {
    if (input[i] >= '0' && input[i] <= '9') {
      num1 = 0;
      while (input[i] >= '0' && input[i] <= '9') {
        num1 = num1 * 10 + (input[i] - '0');
        i++;
      }
      i--;
      push(num1, ' ');
    } else if (input[i] == '+' || input[i] == '-' || input[i] == '*' || input[i] == '/' || input[i] == '^') {
      op = input[i];
    } else if (input[i] == '(') {
      push(0, '(');
    } else if (input[i] == ')') {
      while (stack_top != -1 && stack[stack_top].operator != '(') {
        num2 = pop();
        num1 = pop();
        switch (stack[stack_top].operator) {
          case '+':
            push(num1 + num2, ' ');
            break;
          case '-':
            push(num1 - num2, ' ');
            break;
          case '*':
            push(num1 * num2, ' ');
            break;
          case '/':
            push(num1 / num2, ' ');
            break;
          case '^':
            push(pow(num1, num2), ' ');
            break;
        }
        stack_top--;
      }
      if (stack_top == -1) {
        printf("Error: mismatched parentheses\n");
        exit(1);
      }
      pop();
    }
  }

  while (stack_top != -1) {
    num2 = pop();
    num1 = pop();
    switch (stack[stack_top].operator) {
      case '+':
        push(num1 + num2, ' ');
        break;
      case '-':
        push(num1 - num2, ' ');
        break;
      case '*':
        push(num1 * num2, ' ');
        break;
      case '/':
        push(num1 / num2, ' ');
        break;
      case '^':
        push(pow(num1, num2), ' ');
        break;
    }
    stack_top--;
  }

  printf("Result: %.2f\n", stack[0].value);

  return 0;
}