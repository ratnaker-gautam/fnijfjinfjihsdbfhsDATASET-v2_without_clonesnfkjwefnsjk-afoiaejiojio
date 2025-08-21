//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

void calculate(double *a, double *b, char op) {
  switch (op) {
  case '+': *a += *b; break;
  case '-': *a -= *b; break;
  case '*': *a *= *b; break;
  case '/': *a /= *b; break;
  case '^': *a = pow(*a, *b); break;
  case '%': *a = fmod(*a, *b); break;
  }
}

void display(double *a, char op, double *b) {
  printf("%g %c %g = %g\n", *a, op, *b, *a);
}

void welcome(void) {
  printf("Welcome to the Shape Shifting Calculator!\n");
  printf("This calculator can perform basic arithmetic operations on two numbers.\n");
  printf("The operations supported are:\n");
  printf("- Addition (+)\n");
  printf("- Subtraction (-)\n");
  printf("- Multiplication (*)\n");
  printf("- Division (/)\n");
  printf("- Exponentiation (^)\n");
  printf("- Modulus (%)\n");
}

int main(void) {
  double a, b;
  char op;
  
  welcome();
  
  printf("Enter the first number: ");
  scanf("%g", &a);
  printf("Enter the second number: ");
  scanf("%g", &b);
  printf("Enter the operation to perform (+, -, *, /, ^, %%): ");
  scanf(" %c", &op);
  
  calculate(&a, &b, op);
  display(&a, op, &b);
  
  return 0;
}