//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: brave
// A brave Scientific Calculator Implementation in C

#include <stdio.h>
#include <math.h>

// Function prototypes
double add(double, double);
double subtract(double, double);
double multiply(double, double);
double divide(double, double);
double power(double, double);
double square_root(double);
double absolute_value(double);
double sine(double);
double cosine(double);
double tangent(double);
double inverse_sine(double);
double inverse_cosine(double);
double inverse_tangent(double);
double natural_logarithm(double);
double base_10_logarithm(double);

// Main function
int main() {
  // Declare variables
  double num1, num2, result;
  int choice;

  // Display menu
  printf("Scientific Calculator\n");
  printf("1. Add\n");
  printf("2. Subtract\n");
  printf("3. Multiply\n");
  printf("4. Divide\n");
  printf("5. Power\n");
  printf("6. Square Root\n");
  printf("7. Absolute Value\n");
  printf("8. Sine\n");
  printf("9. Cosine\n");
  printf("10. Tangent\n");
  printf("11. Inverse Sine\n");
  printf("12. Inverse Cosine\n");
  printf("13. Inverse Tangent\n");
  printf("14. Natural Logarithm\n");
  printf("15. Base 10 Logarithm\n");
  printf("Enter your choice: ");
  scanf("%d", &choice);

  // Get the numbers
  printf("Enter the first number: ");
  scanf("%lf", &num1);
  printf("Enter the second number: ");
  scanf("%lf", &num2);

  // Perform the calculation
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
      result = square_root(num1);
      break;
    case 7:
      result = absolute_value(num1);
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
      result = inverse_sine(num1);
      break;
    case 12:
      result = inverse_cosine(num1);
      break;
    case 13:
      result = inverse_tangent(num1);
      break;
    case 14:
      result = natural_logarithm(num1);
      break;
    case 15:
      result = base_10_logarithm(num1);
      break;
    default:
      printf("Invalid choice\n");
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

double power(double num1, double num2) {
  return pow(num1, num2);
}

double square_root(double num) {
  return sqrt(num);
}

double absolute_value(double num) {
  return fabs(num);
}

double sine(double num) {
  return sin(num);
}

double cosine(double num) {
  return cos(num);
}

double tangent(double num) {
  return tan(num);
}

double inverse_sine(double num) {
  return asin(num);
}

double inverse_cosine(double num) {
  return acos(num);
}

double inverse_tangent(double num) {
  return atan(num);
}

double natural_logarithm(double num) {
  return log(num);
}

double base_10_logarithm(double num) {
  return log10(num);
}