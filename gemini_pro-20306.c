//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Dennis Ritchie
#include <math.h>
#include <stdio.h>

#define PI 3.14159

typedef enum {
  ADD, SUB, MUL, DIV, POW, SIN, COS, TAN, LOG
} operation_t;

double calculate(double a, double b, operation_t op) {
  switch (op) {
    case ADD:
      return a + b;
    case SUB:
      return a - b;
    case MUL:
      return a * b;
    case DIV:
      return a / b;
    case POW:
      return pow(a, b);
    case SIN:
      return sin(a);
    case COS:
      return cos(a);
    case TAN:
      return tan(a);
    case LOG:
      return log(a);
    default:
      return NAN;
  }
}

int main() {
  double a, b;
  char op;
  while (1) {
    printf("Enter two numbers and an operator (e.g., 1 + 2): ");
    scanf("%lf %c %lf", &a, &op, &b);
    switch (op) {
      case '+':
        printf("%lf %c %lf = %lf\n", a, op, b, calculate(a, b, ADD));
        break;
      case '-':
        printf("%lf %c %lf = %lf\n", a, op, b, calculate(a, b, SUB));
        break;
      case '*':
        printf("%lf %c %lf = %lf\n", a, op, b, calculate(a, b, MUL));
        break;
      case '/':
        if (b == 0) {
          printf("Error: division by zero\n");
        } else {
          printf("%lf %c %lf = %lf\n", a, op, b, calculate(a, b, DIV));
        }
        break;
      case '^':
        printf("%lf %c %lf = %lf\n", a, op, b, calculate(a, b, POW));
        break;
      case 's':
        printf("sin(%lf) = %lf\n", a, calculate(a, 0, SIN));
        break;
      case 'c':
        printf("cos(%lf) = %lf\n", a, calculate(a, 0, COS));
        break;
      case 't':
        printf("tan(%lf) = %lf\n", a, calculate(a, 0, TAN));
        break;
      case 'l':
        if (a <= 0) {
          printf("Error: log of non-positive number\n");
        } else {
          printf("log(%lf) = %lf\n", a, calculate(a, 0, LOG));
        }
        break;
      default:
        printf("Error: invalid operator\n");
        break;
    }
  }
  return 0;
}