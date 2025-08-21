//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
  // Define the constants
  const double PI = 3.14159265358979323846;
  const double E = 2.71828182845904523536;

  // Define the variables
  double x, y, z;

  // Get the input from the user
  printf("Enter the value of x: ");
  scanf("%lf", &x);
  printf("Enter the value of y: ");
  scanf("%lf", &y);
  printf("Enter the value of z: ");
  scanf("%lf", &z);

  // Calculate the results
  double result1 = pow(x, y);
  double result2 = sqrt(x);
  double result3 = exp(x);
  double result4 = log(x);
  double result5 = sin(x);
  double result6 = cos(x);
  double result7 = tan(x);
  double result8 = asin(x);
  double result9 = acos(x);
  double result10 = atan(x);
  double result11 = sinh(x);
  double result12 = cosh(x);
  double result13 = tanh(x);
  double result14 = asinh(x);
  double result15 = acosh(x);
  double result16 = atanh(x);

  // Print the results
  printf("The result of pow(x, y) is: %lf\n", result1);
  printf("The result of sqrt(x) is: %lf\n", result2);
  printf("The result of exp(x) is: %lf\n", result3);
  printf("The result of log(x) is: %lf\n", result4);
  printf("The result of sin(x) is: %lf\n", result5);
  printf("The result of cos(x) is: %lf\n", result6);
  printf("The result of tan(x) is: %lf\n", result7);
  printf("The result of asin(x) is: %lf\n", result8);
  printf("The result of acos(x) is: %lf\n", result9);
  printf("The result of atan(x) is: %lf\n", result10);
  printf("The result of sinh(x) is: %lf\n", result11);
  printf("The result of cosh(x) is: %lf\n", result12);
  printf("The result of tanh(x) is: %lf\n", result13);
  printf("The result of asinh(x) is: %lf\n", result14);
  printf("The result of acosh(x) is: %lf\n", result15);
  printf("The result of atanh(x) is: %lf\n", result16);

  return 0;
}