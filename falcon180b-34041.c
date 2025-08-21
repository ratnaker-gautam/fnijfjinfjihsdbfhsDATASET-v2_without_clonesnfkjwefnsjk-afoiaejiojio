//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: genious
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846
#define E 2.71828182845904523536

int main() {
  double x, y, z;
  int n, m;
  char op;

  printf("Enter an operation in the format: x op y = z\n");
  scanf("%lf %c %lf = %lf", &x, &op, &y, &z);

  switch(op) {
    case '+':
      z = x + y;
      break;
    case '-':
      z = x - y;
      break;
    case '*':
      z = x * y;
      break;
    case '/':
      if(y == 0) {
        printf("Error: Division by zero\n");
        return 1;
      }
      z = x / y;
      break;
    case '^':
      z = pow(x, y);
      break;
    case's':
      z = sin(x);
      break;
    case 'c':
      z = cos(x);
      break;
    case 't':
      z = tan(x);
      break;
    case 'l':
      z = log(x);
      break;
    case 'e':
      z = exp(x);
      break;
    default:
      printf("Invalid operation\n");
      return 1;
  }

  printf("Result: %lf\n", z);
  return 0;
}