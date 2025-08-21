//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: single-threaded
#include <stdio.h>
#include <math.h>

int main() {
  // Define variables
  int num1, num2, num3;
  float result;

  // Get input from the user
  printf("Enter three numbers: ");
  scanf("%d %d %d", &num1, &num2, &num3);

  // Calculate the sum of the three numbers
  result = num1 + num2 + num3;

  // Calculate the average of the three numbers
  result = result / 3.0;

  // Calculate the square root of the sum of the three numbers
  result = sqrt(num1 + num2 + num3);

  // Calculate the cube of the average of the three numbers
  result = pow(result, 3);

  // Calculate the absolute value of the difference between the first and second numbers
  result = fabs(num1 - num2);

  // Calculate the remainder when the first number is divided by the second number
  result = fmod(num1, num2);

  // Calculate the sine of the third number
  result = sin(num3);

  // Calculate the cosine of the third number
  result = cos(num3);

  // Calculate the tangent of the third number
  result = tan(num3);

  // Print the results
  printf("The sum of the three numbers is: %f\n", result);
  printf("The average of the three numbers is: %f\n", result);
  printf("The square root of the sum of the three numbers is: %f\n", result);
  printf("The cube of the average of the three numbers is: %f\n", result);
  printf("The absolute value of the difference between the first and second numbers is: %f\n", result);
  printf("The remainder when the first number is divided by the second number is: %f\n", result);
  printf("The sine of the third number is: %f\n", result);
  printf("The cosine of the third number is: %f\n", result);
  printf("The tangent of the third number is: %f\n", result);

  return 0;
}