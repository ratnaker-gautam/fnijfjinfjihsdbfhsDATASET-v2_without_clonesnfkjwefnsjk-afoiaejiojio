//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>

#define MAX_STACK_SIZE 256

typedef struct {
  double value;
  char *name;
} Variable;

typedef struct {
  double *stack;
  int top;
  Variable variables[26];
} Calculator;

Calculator calculator;

double pop() {
  if (calculator.top <= 0) {
    printf("Error: Stack empty\n");
    exit(1);
  }
  return calculator.stack[--calculator.top];
}

void push(double value) {
  if (calculator.top >= MAX_STACK_SIZE) {
    printf("Error: Stack full\n");
    exit(1);
  }
  calculator.stack[calculator.top++] = value;
}

Variable *get_variable(char name) {
  int index = tolower(name) - 'a';
  if (index < 0 || index >= 26) {
    printf("Error: Variable %c is not defined\n", name);
    exit(1);
  }
  return &calculator.variables[index];
}

int main() {
  calculator.stack = malloc(MAX_STACK_SIZE * sizeof(double));
  calculator.top = 0;

  char input[1024];
  while (1) {
    printf("> ");
    fgets(input, sizeof(input), stdin);
    if (strlen(input) == 0) {
      continue;
    }

    char *token = strtok(input, " \n");
    while (token != NULL) {
      if (isdigit(*token)) {
        push(atof(token));
      } else if (*token == '+') {
        push(pop() + pop());
      } else if (*token == '-') {
        push(-pop() + pop());
      } else if (*token == '*') {
        push(pop() * pop());
      } else if (*token == '/') {
        double divisor = pop();
        push(pop() / divisor);
      } else if (*token == '^') {
        push(pow(pop(), pop()));
      } else if (*token == '%') {
        double dividend = pop();
        push(fmod(pop(), dividend));
      } else if (*token == '!') {
        push(tgamma(pop() + 1));
      } else if (*token == 'sin') {
        push(sin(pop()));
      } else if (*token == 'cos') {
        push(cos(pop()));
      } else if (*token == 'tan') {
        push(tan(pop()));
      } else if (*token == 'asin') {
        push(asin(pop()));
      } else if (*token == 'acos') {
        push(acos(pop()));
      } else if (*token == 'atan') {
        push(atan(pop()));
      } else if (*token == 'sinh') {
        push(sinh(pop()));
      } else if (*token == 'cosh') {
        push(cosh(pop()));
      } else if (*token == 'tanh') {
        push(tanh(pop()));
      } else if (*token == 'asinh') {
        push(asinh(pop()));
      } else if (*token == 'acosh') {
        push(acosh(pop()));
      } else if (*token == 'atanh') {
        push(atanh(pop()));
      } else if (*token == 'sqrt') {
        push(sqrt(pop()));
      } else if (*token == 'log') {
        push(log10(pop()));
      } else if (*token == 'ln') {
        push(log(pop()));
      } else if (*token == 'exp') {
        push(exp(pop()));
      } else if (*token == 'abs') {
        push(fabs(pop()));
      } else if (*token == 'ceil') {
        push(ceil(pop()));
      } else if (*token == 'floor') {
        push(floor(pop()));
      } else if (*token == 'round') {
        push(round(pop()));
      } else if (*token == 'trunc') {
        push(trunc(pop()));
      } else if (*token == 'let') {
        char name = token[3];
        Variable *variable = get_variable(name);
        variable->name = token + 5;
        variable->value = pop();
      } else if (*token == 'get') {
        Variable *variable = get_variable(token[3]);
        push(variable->value);
      } else if (*token == 'print') {
        printf("%f\n", pop());
      } else if (*token == "exit") {
        exit(0);
      }
      token = strtok(NULL, " \n");
    }
  }
}