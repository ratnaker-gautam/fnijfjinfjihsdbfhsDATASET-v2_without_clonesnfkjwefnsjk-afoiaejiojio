//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to print the menu
void print_menu() {
  printf("Scientific Calculator\n");
  printf("--------------------\n");
  printf("1. Addition\n");
  printf("2. Subtraction\n");
  printf("3. Multiplication\n");
  printf("4. Division\n");
  printf("5. Square root\n");
  printf("6. Power\n");
  printf("7. Logarithm\n");
  printf("8. Sine\n");
  printf("9. Cosine\n");
  printf("10. Tangent\n");
  printf("11. Exit\n");
}

// Function to get the user's choice
int get_choice() {
  int choice;
  printf("Enter your choice: ");
  scanf("%d", &choice);
  return choice;
}

// Function to perform the addition operation
double addition(double num1, double num2) {
  return num1 + num2;
}

// Function to perform the subtraction operation
double subtraction(double num1, double num2) {
  return num1 - num2;
}

// Function to perform the multiplication operation
double multiplication(double num1, double num2) {
  return num1 * num2;
}

// Function to perform the division operation
double division(double num1, double num2) {
  return num1 / num2;
}

// Function to perform the square root operation
double square_root(double num) {
  return sqrt(num);
}

// Function to perform the power operation
double power(double num1, double num2) {
  return pow(num1, num2);
}

// Function to perform the logarithm operation
double logarithm(double num) {
  return log10(num);
}

// Function to perform the sine operation
double sine(double num) {
  return sin(num);
}

// Function to perform the cosine operation
double cosine(double num) {
  return cos(num);
}

// Function to perform the tangent operation
double tangent(double num) {
  return tan(num);
}

// Main function
int main() {
  // Print the menu
  print_menu();

  // Get the user's choice
  int choice = get_choice();

  // Perform the selected operation
  double num1, num2, result;
  switch (choice) {
    case 1:
      printf("Enter two numbers: ");
      scanf("%lf %lf", &num1, &num2);
      result = addition(num1, num2);
      printf("Result: %lf\n", result);
      break;
    case 2:
      printf("Enter two numbers: ");
      scanf("%lf %lf", &num1, &num2);
      result = subtraction(num1, num2);
      printf("Result: %lf\n", result);
      break;
    case 3:
      printf("Enter two numbers: ");
      scanf("%lf %lf", &num1, &num2);
      result = multiplication(num1, num2);
      printf("Result: %lf\n", result);
      break;
    case 4:
      printf("Enter two numbers: ");
      scanf("%lf %lf", &num1, &num2);
      result = division(num1, num2);
      printf("Result: %lf\n", result);
      break;
    case 5:
      printf("Enter a number: ");
      scanf("%lf", &num1);
      result = square_root(num1);
      printf("Result: %lf\n", result);
      break;
    case 6:
      printf("Enter two numbers: ");
      scanf("%lf %lf", &num1, &num2);
      result = power(num1, num2);
      printf("Result: %lf\n", result);
      break;
    case 7:
      printf("Enter a number: ");
      scanf("%lf", &num1);
      result = logarithm(num1);
      printf("Result: %lf\n", result);
      break;
    case 8:
      printf("Enter an angle in degrees: ");
      scanf("%lf", &num1);
      result = sine(num1);
      printf("Result: %lf\n", result);
      break;
    case 9:
      printf("Enter an angle in degrees: ");
      scanf("%lf", &num1);
      result = cosine(num1);
      printf("Result: %lf\n", result);
      break;
    case 10:
      printf("Enter an angle in degrees: ");
      scanf("%lf", &num1);
      result = tangent(num1);
      printf("Result: %lf\n", result);
      break;
    case 11:
      exit(0);
    default:
      printf("Invalid choice!\n");
  }

  return 0;
}