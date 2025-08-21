//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Function to print a funny message
void print_funny_message() {
  printf("\nHey there, number cruncher!\n");
  printf("Let's do some math, shall we?\n");
  printf("But first, a little joke for you:\n");
  printf("Why was the math book feeling sad?\n");
  printf("Because it was full of problems!\n\n");
}

// Function to get a number from the user
double get_number() {
  double number;
  printf("Enter a number, my friend: ");
  scanf("%lf", &number);
  return number;
}

// Function to perform a calculation
double calculate(char operator, double num1, double num2) {
  double result;
  switch (operator) {
    case '+':
      result = num1 + num2;
      break;
    case '-':
      result = num1 - num2;
      break;
    case '*':
      result = num1 * num2;
      break;
    case '/':
      if (num2 == 0) {
        printf("Oops, you can't divide by zero, silly!\n");
        return NAN;  // Return Not-a-Number
      }
      result = num1 / num2;
      break;
    case '^':
      result = pow(num1, num2);
      break;
    default:
      printf("Invalid operator, try again.\n");
      return NAN;
  }
  return result;
}

// Function to print the result
void print_result(double result) {
  if (isnan(result)) {
    printf("Oops, something went wrong! Try again.\n");
  } else {
    printf("Voilà! The result is: %lf\n", result);
  }
}

// Main function
int main() {
  // Print a funny message
  print_funny_message();

  // Get the first number from the user
  double num1 = get_number();

  // Get the operator from the user
  char operator;
  printf("Enter an operator (+, -, *, /, ^): ");
  scanf(" %c", &operator);

  // Get the second number from the user
  double num2 = get_number();

  // Perform the calculation
  double result = calculate(operator, num1, num2);

  // Print the result
  print_result(result);

  return 0;
}