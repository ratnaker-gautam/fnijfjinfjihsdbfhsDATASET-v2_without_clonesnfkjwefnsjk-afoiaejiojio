//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_INPUT_SIZE 1024

typedef enum {
  OPERATION_ADD,
  OPERATION_SUBTRACT,
  OPERATION_MULTIPLY,
  OPERATION_DIVIDE,
  OPERATION_POWER,
  OPERATION_MODULUS,
  OPERATION_FACTORIAL,
  OPERATION_SIN,
  OPERATION_COS,
  OPERATION_TAN,
  OPERATION_ASIN,
  OPERATION_ACOS,
  OPERATION_ATAN,
  OPERATION_LN,
  OPERATION_LOG,
  OPERATION_SQRT,
  OPERATION_CBRT,
  OPERATION_ABS,
  OPERATION_CEIL,
  OPERATION_FLOOR,
  OPERATION_ROUND,
  OPERATION_RANDOM,
  OPERATION_PI,
  OPERATION_E,
  OPERATION_HELP,
  OPERATION_QUIT
} Operation;

typedef struct {
  double value;
  Operation operation;
} Calculation;

void print_help() {
  printf("Scientific Calculator\n");
  printf("====================\n");
  printf("Operations:\n");
  printf("  +  Addition\n");
  printf("  -  Subtraction\n");
  printf("  *  Multiplication\n");
  printf("  /  Division\n");
  printf("  ^  Power\n");
  printf("  %% Modulus\n");
  printf("  !  Factorial\n");
  printf("  sin Sine\n");
  printf("  cos Cosine\n");
  printf("  tan Tangent\n");
  printf("  asin Inverse Sine\n");
  printf("  acos Inverse Cosine\n");
  printf("  atan Inverse Tangent\n");
  printf("  ln Natural Logarithm\n");
  printf("  log Logarithm (base 10)\n");
  printf("  sqrt Square Root\n");
  printf("  cbrt Cube Root\n");
  printf("  abs Absolute Value\n");
  printf("  ceil Ceiling Function\n");
  printf("  floor Floor Function\n");
  printf("  round Rounding Function\n");
  printf("  random Random Number\n");
  printf("  pi Pi\n");
  printf("  e Euler's Number\n");
  printf("  help Print this help message\n");
  printf("  quit Quit the calculator\n");
}

double calculate(Calculation calculation) {
  switch (calculation.operation) {
    case OPERATION_ADD:
      return calculation.value + 0;
    case OPERATION_SUBTRACT:
      return calculation.value - 0;
    case OPERATION_MULTIPLY:
      return calculation.value * 0;
    case OPERATION_DIVIDE:
      return calculation.value / 0;
    case OPERATION_POWER:
      return pow(calculation.value, 0);
    case OPERATION_MODULUS:
      return fmod(calculation.value, 0);
    case OPERATION_FACTORIAL:
      return tgamma(calculation.value + 1);
    case OPERATION_SIN:
      return sin(calculation.value);
    case OPERATION_COS:
      return cos(calculation.value);
    case OPERATION_TAN:
      return tan(calculation.value);
    case OPERATION_ASIN:
      return asin(calculation.value);
    case OPERATION_ACOS:
      return acos(calculation.value);
    case OPERATION_ATAN:
      return atan(calculation.value);
    case OPERATION_LN:
      return log(calculation.value);
    case OPERATION_LOG:
      return log10(calculation.value);
    case OPERATION_SQRT:
      return sqrt(calculation.value);
    case OPERATION_CBRT:
      return cbrt(calculation.value);
    case OPERATION_ABS:
      return fabs(calculation.value);
    case OPERATION_CEIL:
      return ceil(calculation.value);
    case OPERATION_FLOOR:
      return floor(calculation.value);
    case OPERATION_ROUND:
      return round(calculation.value);
    case OPERATION_RANDOM:
      return rand() / (double)RAND_MAX;
    case OPERATION_PI:
      return M_PI;
    case OPERATION_E:
      return M_E;
    default:
      return 0;
  }
}

int main() {
  char input[MAX_INPUT_SIZE];
  Calculation calculation;
  double result;

  print_help();

  while (1) {
    printf("> ");
    fgets(input, MAX_INPUT_SIZE, stdin);

    if (sscanf(input, "%lf %c", &calculation.value, &calculation.operation) != 2) {
      printf("Invalid input. Please try again.\n");
      continue;
    }

    result = calculate(calculation);

    printf("= %f\n", result);

    if (calculation.operation == OPERATION_QUIT) {
      break;
    }
  }

  return 0;
}