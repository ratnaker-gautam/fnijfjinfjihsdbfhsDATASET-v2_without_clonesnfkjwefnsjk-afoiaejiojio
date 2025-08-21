//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

#define MAX_DIGITS 16

typedef struct ComplexNumber {
  int real;
  int img;
} ComplexNumber;

ComplexNumber complex_number_add(ComplexNumber a, ComplexNumber b) {
  ComplexNumber c;
  c.real = a.real + b.real;
  c.img = a.img + b.img;
  return c;
}

ComplexNumber complex_number_subtract(ComplexNumber a, ComplexNumber b) {
  ComplexNumber c;
  c.real = a.real - b.real;
  c.img = a.img - b.img;
  return c;
}

ComplexNumber complex_number_multiply(ComplexNumber a, ComplexNumber b) {
  ComplexNumber c;
  c.real = (a.real * b.real - a.img * b.img) / 2;
  c.img = (a.real * b.img + a.img * b.real) / 2;
  return c;
}

ComplexNumber complex_number_divide(ComplexNumber a, ComplexNumber b) {
  ComplexNumber c;
  c.real = (a.real * b.real + a.img * b.img) / (b.real * b.real + b.img * b.img);
  c.img = (a.img * b.real - a.real * b.img) / (b.real * b.real + b.img * b.img);
  return c;
}

int main() {
  ComplexNumber a, b, c;
  a.real = 5;
  a.img = 3;
  b.real = 2;
  b.img = 4;

  c = complex_number_add(a, b);
  printf("The sum of %f + %fi and %f + %fi is: %f + %fi\n", a.real, a.img, b.real, b.img, c.real, c.img);

  c = complex_number_subtract(a, b);
  printf("The difference of %f + %fi and %f + %fi is: %f + %fi\n", a.real, a.img, b.real, b.img, c.real, c.img);

  c = complex_number_multiply(a, b);
  printf("The product of %f + %fi and %f + %fi is: %f + %fi\n", a.real, a.img, b.real, b.img, c.real, c.img);

  c = complex_number_divide(a, b);
  printf("The quotient of %f + %fi and %f + %fi is: %f + %fi\n", a.real, a.img, b.real, b.img, c.real, c.img);

  return 0;
}