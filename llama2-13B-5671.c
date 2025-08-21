//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Definition of the scalable math functions
float scaleAdd(float a, float b) {
  return a * b;
}

float scaleMult(float a, float b) {
  return a * b * 2;
}

float scaleSub(float a, float b) {
  return a - b;
}

float scaleDiv(float a, float b) {
  return a / b;
}

// Main function
int main() {
  float num1, num2, result;

  // Scalable math exercises
  printf("Scalable Math Exercises:\n");

  // Exercise 1: Addition
  num1 = 2.5;
  num2 = 3.2;
  result = scaleAdd(num1, num2);
  printf("Addition: %f + %f = %f\n", num1, num2, result);

  // Exercise 2: Multiplication
  num1 = 1.8;
  num2 = 2.4;
  result = scaleMult(num1, num2);
  printf("Multiplication: %f * %f = %f\n", num1, num2, result);

  // Exercise 3: Subtraction
  num1 = 4.3;
  num2 = 2.1;
  result = scaleSub(num1, num2);
  printf("Subtraction: %f - %f = %f\n", num1, num2, result);

  // Exercise 4: Division
  num1 = 7.0;
  num2 = 2.0;
  result = scaleDiv(num1, num2);
  printf("Division: %f / %f = %f\n", num1, num2, result);

  return 0;
}