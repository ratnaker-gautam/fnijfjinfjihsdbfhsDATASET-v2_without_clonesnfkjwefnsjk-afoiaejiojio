//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: careful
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
double power(double base, int exponent) {
  if (exponent == 0) {
    return 1;
  } else if (exponent < 0) {
    return 1 / power(base, -exponent);
  } else {
    return base * power(base, exponent - 1);
  }
}

// Function to calculate the logarithm of a number
double logarithm(double base, double number) {
  if (number <= 0) {
    printf("Error: Logarithm of a non-positive number is undefined.\n");
    return NAN;
  } else if (base <= 0) {
    printf("Error: Logarithm with a non-positive base is undefined.\n");
    return NAN;
  } else {
    return log(number) / log(base);
  }
}

// Function to calculate the trigonometric sine of a number
double sine(double angle) {
  return sin(angle);
}

// Function to calculate the trigonometric cosine of a number
double cosine(double angle) {
  return cos(angle);
}

// Function to calculate the trigonometric tangent of a number
double tangent(double angle) {
  return tan(angle);
}

// Function to calculate the inverse trigonometric sine of a number
double arcsine(double value) {
  if (value < -1 || value > 1) {
    printf("Error: Inverse sine of a value outside the range [-1, 1] is undefined.\n");
    return NAN;
  } else {
    return asin(value);
  }
}

// Function to calculate the inverse trigonometric cosine of a number
double arccosine(double value) {
  if (value < -1 || value > 1) {
    printf("Error: Inverse cosine of a value outside the range [-1, 1] is undefined.\n");
    return NAN;
  } else {
    return acos(value);
  }
}

// Function to calculate the inverse trigonometric tangent of a number
double arctangent(double value) {
  return atan(value);
}

// Function to print the menu of the calculator
void printMenu() {
  printf("\nScientific Calculator\n");
  printf("--------------------\n");
  printf("1. Factorial\n");
  printf("2. Power\n");
  printf("3. Logarithm\n");
  printf("4. Sine\n");
  printf("5. Cosine\n");
  printf("6. Tangent\n");
  printf("7. Inverse Sine\n");
  printf("8. Inverse Cosine\n");
  printf("9. Inverse Tangent\n");
  printf("0. Exit\n");
  printf("--------------------\n");
  printf("Enter your choice: ");
}

// Function to get the input from the user
double getInput() {
  double input;
  scanf("%lf", &input);
  return input;
}

// Main function
int main() {
  int choice;
  double number1, number2;

  do {
    printMenu();
    choice = getInput();

    switch (choice) {
      case 1:
        printf("Enter a number: ");
        number1 = getInput();
        printf("Factorial of %lf is %d.\n", number1, factorial(number1));
        break;
      case 2:
        printf("Enter a base: ");
        number1 = getInput();
        printf("Enter an exponent: ");
        number2 = getInput();
        printf("%lf raised to the power of %lf is %lf.\n", number1, number2, power(number1, number2));
        break;
      case 3:
        printf("Enter a base: ");
        number1 = getInput();
        printf("Enter a number: ");
        number2 = getInput();
        printf("Logarithm of %lf to the base %lf is %lf.\n", number2, number1, logarithm(number1, number2));
        break;
      case 4:
        printf("Enter an angle in degrees: ");
        number1 = getInput();
        printf("Sine of %lf degrees is %lf.\n", number1, sine(number1));
        break;
      case 5:
        printf("Enter an angle in degrees: ");
        number1 = getInput();
        printf("Cosine of %lf degrees is %lf.\n", number1, cosine(number1));
        break;
      case 6:
        printf("Enter an angle in degrees: ");
        number1 = getInput();
        printf("Tangent of %lf degrees is %lf.\n", number1, tangent(number1));
        break;
      case 7:
        printf("Enter a value: ");
        number1 = getInput();
        printf("Inverse sine of %lf is %lf degrees.\n", number1, arcsine(number1));
        break;
      case 8:
        printf("Enter a value: ");
        number1 = getInput();
        printf("Inverse cosine of %lf is %lf degrees.\n", number1, arccosine(number1));
        break;
      case 9:
        printf("Enter a value: ");
        number1 = getInput();
        printf("Inverse tangent of %lf is %lf degrees.\n", number1, arctangent(number1));
        break;
      case 0:
        printf("Exiting the calculator.\n");
        break;
      default:
        printf("Invalid choice. Please enter a number between 0 and 9.\n");
    }
  } while (choice != 0);

  return 0;
}