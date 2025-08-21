//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the factorial of a number
int factorial(int n) {
  if (n == 0) {
    return 1;
  } else {
    return n * factorial(n - 1);
  }
}

// Function to calculate the power of a number
double power(double base, double exponent) {
  return pow(base, exponent);
}

// Function to calculate the logarithm of a number
double logarithm(double number, double base) {
  return log(number) / log(base);
}

// Function to calculate the sine of an angle
double sine(double angle) {
  return sin(angle);
}

// Function to calculate the cosine of an angle
double cosine(double angle) {
  return cos(angle);
}

// Function to calculate the tangent of an angle
double tangent(double angle) {
  return tan(angle);
}

// Function to calculate the arc sine of a number
double arcsine(double number) {
  return asin(number);
}

// Function to calculate the arc cosine of a number
double arccosine(double number) {
  return acos(number);
}

// Function to calculate the arc tangent of a number
double arctangent(double number) {
  return atan(number);
}

// Function to calculate the hyperbolic sine of a number
double hyperbolic_sine(double number) {
  return sinh(number);
}

// Function to calculate the hyperbolic cosine of a number
double hyperbolic_cosine(double number) {
  return cosh(number);
}

// Function to calculate the hyperbolic tangent of a number
double hyperbolic_tangent(double number) {
  return tanh(number);
}

// Main function
int main() {
  // Get the input from the user
  int choice;
  double number1, number2;

  printf("Enter your choice:\n");
  printf("1. Factorial\n");
  printf("2. Power\n");
  printf("3. Logarithm\n");
  printf("4. Sine\n");
  printf("5. Cosine\n");
  printf("6. Tangent\n");
  printf("7. Arc sine\n");
  printf("8. Arc cosine\n");
  printf("9. Arc tangent\n");
  printf("10. Hyperbolic sine\n");
  printf("11. Hyperbolic cosine\n");
  printf("12. Hyperbolic tangent\n");

  scanf("%d", &choice);

  // Get the numbers from the user
  printf("Enter the first number:\n");
  scanf("%lf", &number1);

  if (choice != 1 && choice != 10 && choice != 11 && choice != 12) {
    printf("Enter the second number:\n");
    scanf("%lf", &number2);
  }

  // Calculate the result
  double result;
  switch (choice) {
    case 1:
      result = factorial(number1);
      break;
    case 2:
      result = power(number1, number2);
      break;
    case 3:
      result = logarithm(number1, number2);
      break;
    case 4:
      result = sine(number1);
      break;
    case 5:
      result = cosine(number1);
      break;
    case 6:
      result = tangent(number1);
      break;
    case 7:
      result = arcsine(number1);
      break;
    case 8:
      result = arccosine(number1);
      break;
    case 9:
      result = arctangent(number1);
      break;
    case 10:
      result = hyperbolic_sine(number1);
      break;
    case 11:
      result = hyperbolic_cosine(number1);
      break;
    case 12:
      result = hyperbolic_tangent(number1);
      break;
    default:
      printf("Invalid choice\n");
      return 1;
  }

  // Print the result
  printf("The result is: %lf\n", result);

  return 0;
}