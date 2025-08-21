//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to print the menu
void printMenu() {
  printf("Scientific Calculator\n");
  printf("=====================\n");
  printf("1. Addition\n");
  printf("2. Subtraction\n");
  printf("3. Multiplication\n");
  printf("4. Division\n");
  printf("5. Power\n");
  printf("6. Square root\n");
  printf("7. Sine\n");
  printf("8. Cosine\n");
  printf("9. Tangent\n");
  printf("10. Exit\n");
}

// Function to get the user's choice
int getChoice() {
  int choice;
  printf("Enter your choice: ");
  scanf("%d", &choice);
  return choice;
}

// Function to perform the calculation
double calculate(int choice, double num1, double num2) {
  double result;
  switch (choice) {
    case 1:
      result = num1 + num2;
      break;
    case 2:
      result = num1 - num2;
      break;
    case 3:
      result = num1 * num2;
      break;
    case 4:
      result = num1 / num2;
      break;
    case 5:
      result = pow(num1, num2);
      break;
    case 6:
      result = sqrt(num1);
      break;
    case 7:
      result = sin(num1);
      break;
    case 8:
      result = cos(num1);
      break;
    case 9:
      result = tan(num1);
      break;
    default:
      printf("Invalid choice\n");
  }
  return result;
}

// Main function
int main() {
  int choice;
  double num1, num2, result;

  do {
    printMenu();
    choice = getChoice();

    if (choice != 10) {
      printf("Enter the first number: ");
      scanf("%lf", &num1);
      printf("Enter the second number: ");
      scanf("%lf", &num2);

      result = calculate(choice, num1, num2);
      printf("Result: %lf\n", result);
    }
  } while (choice != 10);

  return 0;
}