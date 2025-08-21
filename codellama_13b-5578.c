//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: post-apocalyptic
/*
 * Scientific Calculator Implementation in a Post-Apocalyptic Style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_STR_LEN 100
#define PI 3.14159265358979323846

typedef struct {
  double result;
  char operation;
  char *num1;
  char *num2;
} equation;

equation parse_equation(char *str) {
  equation eq;
  char *token;
  token = strtok(str, " ");
  eq.operation = token[0];
  token = strtok(NULL, " ");
  eq.num1 = token;
  token = strtok(NULL, " ");
  eq.num2 = token;
  return eq;
}

double solve_equation(equation eq) {
  double result = 0.0;
  double num1 = atof(eq.num1);
  double num2 = atof(eq.num2);
  switch (eq.operation) {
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
    case '^':
      result = pow(num1, num2);
      break;
    case '%':
      result = fmod(num1, num2);
      break;
    case 's':
      result = sin(num1);
      break;
    case 'c':
      result = cos(num1);
      break;
    case 't':
      result = tan(num1);
      break;
    case 'a':
      result = atan2(num1, num2);
      break;
    case 'e':
      result = exp(num1);
      break;
    case 'l':
      result = log(num1);
      break;
    case 'p':
      result = pow(num1, 1.0 / num2);
      break;
    default:
      result = 0.0;
      break;
  }
  return result;
}

int main() {
  char str[MAX_STR_LEN];
  equation eq;
  printf("Post-Apocalyptic Scientific Calculator\n");
  printf("Enter equation: ");
  scanf("%s", str);
  eq = parse_equation(str);
  printf("Result: %f\n", solve_equation(eq));
  return 0;
}