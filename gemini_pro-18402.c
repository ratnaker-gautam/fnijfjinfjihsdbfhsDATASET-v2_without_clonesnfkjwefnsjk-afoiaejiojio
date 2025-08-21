//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <ctype.h>

typedef struct {
  double x;
  double y;
} complex_number;

typedef enum {
  ADD,
  SUB,
  MUL,
  DIV,
  POW,
  SIN,
  COS,
  TAN,
  ASIN,
  ACOS,
  ATAN,
  SQRT,
  EXIT
} operation;

double get_double(char *prompt) {
  double x;
  printf("%s", prompt);
  scanf("%lf", &x);
  return x;
}

complex_number get_complex_number(char *prompt) {
  complex_number z;
  printf("%s", prompt);
  scanf("%lf %lf", &z.x, &z.y);
  return z;
}

operation get_operation(char *prompt) {
  int op;
  printf("%s", prompt);
  scanf("%d", &op);
  return (operation)op;
}

double perform_operation(double x, double y, operation op) {
  switch (op) {
    case ADD:
      return x + y;
    case SUB:
      return x - y;
    case MUL:
      return x * y;
    case DIV:
      return x / y;
    case POW:
      return pow(x, y);
    default:
      return NAN;
  }
}

complex_number perform_complex_operation(complex_number z1, complex_number z2, operation op) {
  complex_number z;
  switch (op) {
    case ADD:
      z.x = z1.x + z2.x;
      z.y = z1.y + z2.y;
      return z;
    case SUB:
      z.x = z1.x - z2.x;
      z.y = z1.y - z2.y;
      return z;
    case MUL:
      z.x = z1.x * z2.x - z1.y * z2.y;
      z.y = z1.x * z2.y + z1.y * z2.x;
      return z;
    case DIV:
      double denominator = z2.x * z2.x + z2.y * z2.y;
      z.x = (z1.x * z2.x + z1.y * z2.y) / denominator;
      z.y = (z1.y * z2.x - z1.x * z2.y) / denominator;
      return z;
    default:
      return (complex_number){NAN, NAN};
  }
}

double perform_unary_operation(double x, operation op) {
  switch (op) {
    case SIN:
      return sin(x);
    case COS:
      return cos(x);
    case TAN:
      return tan(x);
    case ASIN:
      return asin(x);
    case ACOS:
      return acos(x);
    case ATAN:
      return atan(x);
    case SQRT:
      return sqrt(x);
    default:
      return NAN;
  }
}

void print_double(double x) {
  printf("%.6f\n", x);
}

void print_complex_number(complex_number z) {
  printf("(%.6f, %.6f)\n", z.x, z.y);
}

bool is_valid_operation(operation op) {
  return op >= ADD && op <= EXIT;
}

bool is_valid_complex_operation(operation op) {
  return op >= ADD && op <= DIV;
}

bool is_valid_unary_operation(operation op) {
  return op >= SIN && op <= SQRT;
}

int main() {
  bool running = true;
  while (running) {
    int choice;
    printf("\nScientific Calculator\n");
    printf("1. Real number operations\n");
    printf("2. Complex number operations\n");
    printf("3. Unary operations\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    switch (choice) {
      case 1: {
        double x = get_double("Enter the first number: ");
        double y = get_double("Enter the second number: ");
        operation op = get_operation("Enter the operation (0: +, 1: -, 2: *, 3: /, 4: ^): ");
        if (!is_valid_operation(op)) {
          printf("Invalid operation\n");
          continue;
        }
        double result = perform_operation(x, y, op);
        if (isnan(result)) {
          printf("Invalid operation for the given numbers\n");
        } else {
          printf("Result: ");
          print_double(result);
        }
        break;
      }
      case 2: {
        complex_number z1 = get_complex_number("Enter the first complex number (real part first): ");
        complex_number z2 = get_complex_number("Enter the second complex number (real part first): ");
        operation op = get_operation("Enter the operation (0: +, 1: -, 2: *, 3: /): ");
        if (!is_valid_complex_operation(op)) {
          printf("Invalid operation\n");
          continue;
        }
        complex_number result = perform_complex_operation(z1, z2, op);
        if (isnan(result.x) || isnan(result.y)) {
          printf("Invalid operation for the given complex numbers\n");
        } else {
          printf("Result: ");
          print_complex_number(result);
        }
        break;
      }
      case 3: {
        double x = get_double("Enter the number: ");
        operation op = get_operation("Enter the operation (0: sin, 1: cos, 2: tan, 3: asin, 4: acos, 5: atan, 6: sqrt): ");
        if (!is_valid_unary_operation(op)) {
          printf("Invalid operation\n");
          continue;
        }
        double result = perform_unary_operation(x, op);
        if (isnan(result)) {
          printf("Invalid operation for the given number\n");
        } else {
          printf("Result: ");
          print_double(result);
        }
        break;
      }
      case 4:
        running = false;
        break;
      default:
        printf("Invalid choice\n");
        break;
    }
  }
  return 0;
}