//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void display(double result) {
  printf("=> %.15g\n", result);
}

int main() {
  char op;
  double a, b;
  printf("Enter two numbers: ");
  scanf("%lf %lf", &a, &b);
  printf("Enter the operator (+, -, *, /): ");
  scanf(" %c", &op);

  switch (op) {
  case '+':
    display(a + b);
    break;
  case '-':
    display(a - b);
    break;
  case '*':
    display(a * b);
    break;
  case '/':
    if (b == 0) {
      printf("Error: Division by zero\n");
    } else {
      display(a / b);
    }
    break;
  case '^':
    display(pow(a, b));
    break;
  case 's':
    display(sin(a));
    break;
  case 'c':
    display(cos(a));
    break;
  case 't':
    display(tan(a));
    break;
  case 'l':
    display(log(a));
    break;
  default:
    printf("Invalid operator\n");
  }

  return 0;
}