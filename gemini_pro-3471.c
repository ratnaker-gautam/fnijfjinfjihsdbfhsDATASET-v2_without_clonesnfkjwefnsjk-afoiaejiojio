//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to print the menu
void print_menu() {
  printf("\nScientific Calculator\n");
  printf("---------------------\n");
  printf("1. Addition\n");
  printf("2. Subtraction\n");
  printf("3. Multiplication\n");
  printf("4. Division\n");
  printf("5. Exponentiation\n");
  printf("6. Square root\n");
  printf("7. Sine\n");
  printf("8. Cosine\n");
  printf("9. Tangent\n");
  printf("10. Exit\n");
  printf("---------------------\n");
  printf("Enter your choice: ");
}

// Function to get the user's choice
int get_choice() {
  int choice;
  scanf("%d", &choice);
  return choice;
}

// Function to get two numbers from the user
void get_numbers(double *num1, double *num2) {
  printf("Enter the first number: ");
  scanf("%lf", num1);
  printf("Enter the second number: ");
  scanf("%lf", num2);
}

// Function to perform the addition operation
double add(double num1, double num2) {
  return num1 + num2;
}

// Function to perform the subtraction operation
double subtract(double num1, double num2) {
  return num1 - num2;
}

// Function to perform the multiplication operation
double multiply(double num1, double num2) {
  return num1 * num2;
}

// Function to perform the division operation
double divide(double num1, double num2) {
  return num1 / num2;
}

// Function to perform the exponentiation operation
double exponentiate(double num1, double num2) {
  return pow(num1, num2);
}

// Function to perform the square root operation
double square_root(double num) {
  return sqrt(num);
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

// Function to exit the program
void exit_program() {
  printf("Exiting the program...\n");
  exit(0);
}

int main() {
  // Loop until the user chooses to exit
  while (1) {
    // Print the menu
    print_menu();

    // Get the user's choice
    int choice = get_choice();

    // Perform the selected operation
    double num1, num2, result;
    switch (choice) {
      case 1:
        get_numbers(&num1, &num2);
        result = add(num1, num2);
        printf("Result: %.2lf\n", result);
        break;
      case 2:
        get_numbers(&num1, &num2);
        result = subtract(num1, num2);
        printf("Result: %.2lf\n", result);
        break;
      case 3:
        get_numbers(&num1, &num2);
        result = multiply(num1, num2);
        printf("Result: %.2lf\n", result);
        break;
      case 4:
        get_numbers(&num1, &num2);
        result = divide(num1, num2);
        printf("Result: %.2lf\n", result);
        break;
      case 5:
        get_numbers(&num1, &num2);
        result = exponentiate(num1, num2);
        printf("Result: %.2lf\n", result);
        break;
      case 6:
        printf("Enter the number: ");
        scanf("%lf", &num1);
        result = square_root(num1);
        printf("Result: %.2lf\n", result);
        break;
      case 7:
        printf("Enter the angle (in degrees): ");
        scanf("%lf", &num1);
        result = sine(num1);
        printf("Result: %.2lf\n", result);
        break;
      case 8:
        printf("Enter the angle (in degrees): ");
        scanf("%lf", &num1);
        result = cosine(num1);
        printf("Result: %.2lf\n", result);
        break;
      case 9:
        printf("Enter the angle (in degrees): ");
        scanf("%lf", &num1);
        result = tangent(num1);
        printf("Result: %.2lf\n", result);
        break;
      case 10:
        exit_program();
        break;
      default:
        printf("Invalid choice. Please enter a number between 1 and 10.\n");
    }
  }

  return 0;
}