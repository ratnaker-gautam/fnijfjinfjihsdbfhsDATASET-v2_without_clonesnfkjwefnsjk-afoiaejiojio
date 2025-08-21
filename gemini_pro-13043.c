//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Function prototypes
double add(double num1, double num2);
double subtract(double num1, double num2);
double multiply(double num1, double num2);
double divide(double num1, double num2);
double power(double base, double exponent);
double squareRoot(double number);
double factorial(double number);
double sine(double angle);
double cosine(double angle);
double tangent(double angle);
double inverseSine(double sine);
double inverseCosine(double cosine);
double inverseTangent(double tangent);
double naturalLogarithm(double number);
double base10Logarithm(double number);
void printMenu();

int main() {
  // Print the menu
  printMenu();

  // Get the user's choice
  int choice;
  printf("Enter your choice: ");
  scanf("%d", &choice);

  // Get the operands
  double num1, num2;
  if (choice != 10 && choice != 11 && choice != 12 && choice != 13 && choice != 14 && choice != 15 && choice != 16 && choice != 17 && choice != 18) {
    printf("Enter the first number: ");
    scanf("%lf", &num1);
    printf("Enter the second number: ");
    scanf("%lf", &num2);
  }

  // Perform the calculation
  double result;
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
      result = divide(num1, num2);
      break;
    case 5:
      result = power(num1, num2);
      break;
    case 6:
      result = squareRoot(num1);
      break;
    case 7:
      result = factorial(num1);
      break;
    case 8:
      result = sine(num1);
      break;
    case 9:
      result = cosine(num1);
      break;
    case 10:
      result = tangent(num1);
      break;
    case 11:
      result = inverseSine(num1);
      break;
    case 12:
      result = inverseCosine(num1);
      break;
    case 13:
      result = inverseTangent(num1);
      break;
    case 14:
      result = naturalLogarithm(num1);
      break;
    case 15:
      result = base10Logarithm(num1);
      break;
    default:
      printf("Invalid choice.");
  }

  // Print the result
  if (choice != 10 && choice != 11 && choice != 12 && choice != 13 && choice != 14 && choice != 15 && choice != 16 && choice != 17 && choice != 18) {
    printf("Result: %lf\n", result);
  }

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

double factorial(double number) {
  if (number == 0) {
    return 1;
  } else {
    return number * factorial(number - 1);
  }
}

double sine(double angle) {
  return sin(angle);
}

double cosine(double angle) {
  return cos(angle);
}

double tangent(double angle) {
  return tan(angle);
}

double inverseSine(double sine) {
  return asin(sine);
}

double inverseCosine(double cosine) {
  return acos(cosine);
}

double inverseTangent(double tangent) {
  return atan(tangent);
}

double naturalLogarithm(double number) {
  return log(number);
}

double base10Logarithm(double number) {
  return log10(number);
}

void printMenu() {
  printf("Scientific Calculator\n");
  printf("---------------------\n");
  printf("1. Addition\n");
  printf("2. Subtraction\n");
  printf("3. Multiplication\n");
  printf("4. Division\n");
  printf("5. Power\n");
  printf("6. Square Root\n");
  printf("7. Factorial\n");
  printf("8. Sine\n");
  printf("9. Cosine\n");
  printf("10. Tangent\n");
  printf("11. Inverse Sine\n");
  printf("12. Inverse Cosine\n");
  printf("13. Inverse Tangent\n");
  printf("14. Natural Logarithm\n");
  printf("15. Base 10 Logarithm\n");
  printf("16. Exit\n");
}