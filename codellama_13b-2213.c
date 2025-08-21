//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct Calculator {
  double result;
};

void calculate(struct Calculator *calc, char op, double num) {
  switch (op) {
    case '+':
      calc->result += num;
      break;
    case '-':
      calc->result -= num;
      break;
    case '*':
      calc->result *= num;
      break;
    case '/':
      calc->result /= num;
      break;
    case '^':
      calc->result = pow(calc->result, num);
      break;
    case '%':
      calc->result = fmod(calc->result, num);
      break;
    case 'S':
      calc->result = sqrt(calc->result);
      break;
    case 's':
      calc->result = sin(calc->result);
      break;
    case 'c':
      calc->result = cos(calc->result);
      break;
    case 't':
      calc->result = tan(calc->result);
      break;
    default:
      printf("Invalid operation '%c'\n", op);
      break;
  }
}

int main() {
  struct Calculator calc;
  char op;
  double num;

  printf("Enter an operation (+, -, *, /, ^, %%): ");
  scanf("%c", &op);

  printf("Enter a number: ");
  scanf("%lf", &num);

  calculate(&calc, op, num);

  printf("Result: %lf\n", calc.result);

  return 0;
}