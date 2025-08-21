//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
double add(double num1, double num2);
double subtract(double num1, double num2);
double multiply(double num1, double num2);
double divide(double num1, double num2);
double power(double base, double exponent);
double squareRoot(double number);
double sine(double angle);
double cosine(double angle);
double tangent(double angle);
double inverseSine(double sine);
double inverseCosine(double cosine);
double inverseTangent(double tangent);

// Main function
int main() {
  // Declare variables
  double num1, num2, result;
  int choice;

  // Display the menu
  printf("Welcome to the Scientific Calculator!\n");
  printf("1. Addition\n");
  printf("2. Subtraction\n");
  printf("3. Multiplication\n");
  printf("4. Division\n");
  printf("5. Power\n");
  printf("6. Square root\n");
  printf("7. Sine\n");
  printf("8. Cosine\n");
  printf("9. Tangent\n");
  printf("10. Inverse sine\n");
  printf("11. Inverse cosine\n");
  printf("12. Inverse tangent\n");
  printf("Enter your choice: ");
  scanf("%d", &choice);

  // Get the numbers from the user
  printf("Enter the first number: ");
  scanf("%lf", &num1);
  printf("Enter the second number: ");
  scanf("%lf", &num2);

  // Perform the calculation based on the user's choice
  switch (choice) {
    case 1:
      result = add(num1, num2);
      break;
    case 2:
      result = subtract(num1, num2);
      break;
    case 3:
      result = multiply(num1, num2);
      break;
    case 4:
      if (num2 == 0) {
        printf("Error: Division by zero is undefined.\n");
        return 1;
      }
      result = divide(num1, num2);
      break;
    case 5:
      result = power(num1, num2);
      break;
    case 6:
      if (num1 < 0) {
        printf("Error: Square root of a negative number is undefined.\n");
        return 1;
      }
      result = squareRoot(num1);
      break;
    case 7:
      result = sine(num1);
      break;
    case 8:
      result = cosine(num1);
      break;
    case 9:
      if (num1 == 90 || num1 == 270) {
        printf("Error: Tangent of 90 degrees and 270 degrees is undefined.\n");
        return 1;
      }
      result = tangent(num1);
      break;
    case 10:
      if (num1 < -1 || num1 > 1) {
        printf("Error: Inverse sine is only defined for values between -1 and 1.\n");
        return 1;
      }
      result = inverseSine(num1);
      break;
    case 11:
      if (num1 < -1 || num1 > 1) {
        printf("Error: Inverse cosine is only defined for values between -1 and 1.\n");
        return 1;
      }
      result = inverseCosine(num1);
      break;
    case 12:
      result = inverseTangent(num1);
      break;
    default:
      printf("Invalid choice.\n");
      return 1;
  }

  // Display the result
  printf("Result: %lf\n", result);

  return 0;
}

// Function definitions

double add(double num1, double num2) {
  return num1 + num2;
}

double subtract(double num1, double num2) {
  return num1 - num2;
}

double multiply(double num1, double num2) {
  return num1 * num2;
}

double divide(double num1, double num2) {
  return num1 / num2;
}

double power(double base, double exponent) {
  return pow(base, exponent);
}

double squareRoot(double number) {
  return sqrt(number);
}

double sine(double angle) {
  return sin(angle * M_PI / 180);
}

double cosine(double angle) {
  return cos(angle * M_PI / 180);
}

double tangent(double angle) {
  return tan(angle * M_PI / 180);
}

double inverseSine(double sine) {
  return asin(sine) * 180 / M_PI;
}

double inverseCosine(double cosine) {
  return acos(cosine) * 180 / M_PI;
}

double inverseTangent(double tangent) {
  return atan(tangent) * 180 / M_PI;
}