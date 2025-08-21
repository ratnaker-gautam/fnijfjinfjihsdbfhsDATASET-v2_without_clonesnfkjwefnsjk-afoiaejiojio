//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to perform basic arithmetic operations
double arithmetic(double num1, double num2, char operator) {
  switch (operator) {
    case '+':
      return num1 + num2;
    case '-':
      return num1 - num2;
    case '*':
      return num1 * num2;
    case '/':
      if (num2 == 0) {
        printf("Error: Division by zero\n");
        exit(1);
      }
      return num1 / num2;
    default:
      printf("Error: Invalid operator\n");
      exit(1);
  }
}

// Function to perform trigonometric operations
double trigonometric(double angle, char operator) {
  switch (operator) {
    case 's':
      return sin(angle * M_PI / 180);
    case 'c':
      return cos(angle * M_PI / 180);
    case 't':
      return tan(angle * M_PI / 180);
    default:
      printf("Error: Invalid operator\n");
      exit(1);
  }
}

// Function to perform logarithmic operations
double logarithmic(double num, char operator) {
  switch (operator) {
    case 'l':
      return log(num);
    case 'e':
      return exp(num);
    default:
      printf("Error: Invalid operator\n");
      exit(1);
  }
}

int main() {
  // Variables to store user input
  double num1, num2;
  char operator, choice;
  
  printf("Welcome to the Scientific Calculator\n");
  printf("---------------------------------\n");
  printf("Options:\n");
  printf("1. Basic Arithmetic Operations\n");
  printf("2. Trigonometric Operations\n");
  printf("3. Logarithmic Operations\n");
  printf("4. Exit\n");
  printf("---------------------------------\n");

  do {
    printf("Enter your choice (1/2/3/4): ");
    scanf(" %c", &choice);

    switch (choice) {
      case '1':
        printf("Enter two numbers and an operator (+, -, *, /): ");
        scanf(" %lf %lf %c", &num1, &num2, &operator);
        printf("Result: %.2f\n", arithmetic(num1, num2, operator));
        break;
      case '2':
        printf("Enter an angle and a trigonometric operator (s, c, t): ");
        scanf(" %lf %c", &num1, &operator);
        printf("Result: %.2f\n", trigonometric(num1, operator));
        break;
      case '3':
        printf("Enter a number and a logarithmic operator (l, e): ");
        scanf(" %lf %c", &num1, &operator);
        printf("Result: %.2f\n", logarithmic(num1, operator));
        break;
      case '4':
        printf("Exiting the calculator\n");
        break;
      default:
        printf("Invalid choice. Please try again.\n");
    }
  } while (choice != '4');

  return 0;
}