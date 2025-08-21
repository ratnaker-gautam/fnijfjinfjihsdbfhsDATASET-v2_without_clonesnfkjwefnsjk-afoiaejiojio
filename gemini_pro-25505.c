//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef enum {
  OP_NONE,
  OP_ADD,
  OP_SUB,
  OP_MUL,
  OP_DIV,
  OP_POW,
  OP_MOD,
  OP_SIN,
  OP_COS,
  OP_TAN,
  OP_ASIN,
  OP_ACOS,
  OP_ATAN
} op_t;

typedef struct {
  double num1;
  double num2;
  op_t op;
} calc_t;

int main() {
  calc_t calc;
  char input[100];

  while (1) {
    printf("> ");
    fgets(input, sizeof(input), stdin);

    if (sscanf(input, "%lf %c %lf", &calc.num1, &calc.op, &calc.num2) != 3) {
      printf("Invalid input\n");
      continue;
    }

    switch (calc.op) {
      case OP_ADD:
        printf("%lf + %lf = %lf\n", calc.num1, calc.num2, calc.num1 + calc.num2);
        break;
      case OP_SUB:
        printf("%lf - %lf = %lf\n", calc.num1, calc.num2, calc.num1 - calc.num2);
        break;
      case OP_MUL:
        printf("%lf * %lf = %lf\n", calc.num1, calc.num2, calc.num1 * calc.num2);
        break;
      case OP_DIV:
        if (calc.num2 == 0) {
          printf("Division by zero\n");
        } else {
          printf("%lf / %lf = %lf\n", calc.num1, calc.num2, calc.num1 / calc.num2);
        }
        break;
      case OP_POW:
        printf("%lf ^ %lf = %lf\n", calc.num1, calc.num2, pow(calc.num1, calc.num2));
        break;
      case OP_MOD:
        if (calc.num2 == 0) {
          printf("Modulo by zero\n");
        } else {
          printf("%lf %% %lf = %lf\n", calc.num1, calc.num2, fmod(calc.num1, calc.num2));
        }
        break;
      case OP_SIN:
        printf("sin(%lf) = %lf\n", calc.num1, sin(calc.num1));
        break;
      case OP_COS:
        printf("cos(%lf) = %lf\n", calc.num1, cos(calc.num1));
        break;
      case OP_TAN:
        printf("tan(%lf) = %lf\n", calc.num1, tan(calc.num1));
        break;
      case OP_ASIN:
        printf("asin(%lf) = %lf\n", calc.num1, asin(calc.num1));
        break;
      case OP_ACOS:
        printf("acos(%lf) = %lf\n", calc.num1, acos(calc.num1));
        break;
      case OP_ATAN:
        printf("atan(%lf) = %lf\n", calc.num1, atan(calc.num1));
        break;
      case OP_NONE:
        printf("No operation specified\n");
        break;
    }
  }

  return 0;
}