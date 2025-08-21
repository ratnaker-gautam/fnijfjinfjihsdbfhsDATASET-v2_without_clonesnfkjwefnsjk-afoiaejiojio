//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Ada Lovelace
// Lovelace's Scientific Calculator

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef enum {
  ADD,
  SUB,
  MUL,
  DIV,
  POW,
  SQRT,
  LOG,
  SIN,
  COS,
  TAN,
  PI
} Operation;

typedef struct {
  double num1;
  double num2;
  Operation op;
} Calculation;

double calculate(const Calculation *calc) {
  switch (calc->op) {
    case ADD: return calc->num1 + calc->num2;
    case SUB: return calc->num1 - calc->num2;
    case MUL: return calc->num1 * calc->num2;
    case DIV: return calc->num1 / calc->num2;
    case POW: return pow(calc->num1, calc->num2);
    case SQRT: return sqrt(calc->num1);
    case LOG: return log(calc->num1);
    case SIN: return sin(calc->num1);
    case COS: return cos(calc->num1);
    case TAN: return tan(calc->num1);
    case PI: return M_PI;
  }
  return 0.0;
}

int main() {
  printf("Welcome to Lovelace's Scientific Calculator!\n");

  Calculation calc;

  while (1) {
    printf("\n");
    printf("Enter your calculation (num1 op num2): ");
    scanf("%lf %d %lf", &calc.num1, &calc.op, &calc.num2);

    double result = calculate(&calc);
    printf("Result: %.3f\n", result);
  }

  return 0;
}