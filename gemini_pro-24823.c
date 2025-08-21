//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_OPERATORS 10

char operators[MAX_OPERATORS] = {'+', '-', '*', '/', '%', '^', '(', ')', '!', '√'};
int precedence[MAX_OPERATORS] = {1, 1, 2, 2, 2, 3, -1, -1, 4, 4};
int associativity[MAX_OPERATORS] = {0, 0, 0, 0, 0, 1, 1, 1, 1, 1};

typedef struct stack {
  int top;
  int *items;
} stack;

stack *create_stack(int size) {
  stack *s = (stack *)malloc(sizeof(stack));
  s->top = -1;
  s->items = (int *)malloc(size * sizeof(int));
  return s;
}

void push(stack *s, int item) { s->items[++s->top] = item; }

int pop(stack *s) { return s->items[s->top--]; }

int peek(stack *s) { return s->items[s->top]; }

int is_empty(stack *s) { return s->top == -1; }

int get_index(char op) {
  for (int i = 0; i < MAX_OPERATORS; i++) {
    if (operators[i] == op) { return i; }
  }
  return -1;
}

int is_operator(char c) { return get_index(c) != -1; }

int is_left_associative(char op) { return associativity[get_index(op)] == 0; }

int has_higher_precedence(char op1, char op2) {
  int index1 = get_index(op1);
  int index2 = get_index(op2);
  return precedence[index1] > precedence[index2];
}

int evaluate(stack * operands, stack * operators) {
  int op1 = pop(operands);
  int op2 = pop(operands);
  char op = pop(operators);
  int index = get_index(op);
  switch (index) {
    case 0:
      return op2 + op1;
    case 1:
      return op2 - op1;
    case 2:
      return op2 * op1;
    case 3:
      return op2 / op1;
    case 4:
      return op2 % op1;
    case 5:
      return pow(op2, op1);
    case 8:
      return factorial(op1);
    case 9:
      return sqrt(op1);
    default:
      return 0;
  }
}

int factorial(int n) {
  int result = 1;
  for (int i = 1; i <= n; i++) { result *= i; }
  return result;
}

int calculate(char *expression) {
  stack *operands = create_stack(strlen(expression));
  stack *operators = create_stack(strlen(expression));
  int i;
  for (i = 0; expression[i] != '\0'; i++) {
    if (expression[i] == ' ') { continue; }
    if (isdigit(expression[i])) {
      int num = 0;
      while (isdigit(expression[i])) { num = num * 10 + (expression[i++] - '0'); }
      i--;
      push(operands, num);
    } else if (is_operator(expression[i])) {
      while (!is_empty(operators) && has_higher_precedence(peek(operators), expression[i]) &&
             (is_left_associative(peek(operators)) || expression[i] == '^')) {
        push(operands, evaluate(operands, operators));
      }
      push(operators, expression[i]);
    }
  }
  while (!is_empty(operators)) { push(operands, evaluate(operands, operators)); }
  return pop(operands);
}

int main() {
  char expression[100];
  printf("Enter a valid mathematical expression: ");
  gets(expression);
  int result = calculate(expression);
  printf("The result of the expression is: %d\n", result);
  return 0;
}