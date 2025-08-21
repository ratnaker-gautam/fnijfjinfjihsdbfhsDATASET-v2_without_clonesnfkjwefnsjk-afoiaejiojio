//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: shocked
// Prepare for computational shockwaves!

#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Constants:
#define PI 3.14159265358979323846
#define E 2.71828182845904523536

// Welcome to the scientific storm!
int main() {
  // Declare your arsenal:
  double num1, num2, result;
  char op;

  // Greet the user:
  printf("Prepare to unleash the computational fury!\n");

  // Brace for impact:
  while (1) {

    // Request inputs:
    printf("\nChoose your weapons: ");
    scanf("%lf %c %lf", &num1, &op, &num2);

    // Calculate the consequences:
    switch (op) {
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
          printf("Division by zero: Boom! Game over!");
          exit(1);
        }
        result = num1 / num2;
        break;
      case 'p':
        result = pow(num1, num2);
        break;
      case 'r':
        result = sqrt(num1);
        break;
      case 's':
        result = sin(num1);
        break;
      case 'c':
        result = cos(num1);
        break;
      case 't':
        result = tan(num1);
        break;
      case 'q':
        exit(0); // Defuse the bomb!
      default:
        printf("Invalid operation: Malfunction detected!");
        continue; // Abort mission!
    }

    // Announce the verdict:
    printf("Result: %lf\n", result);

    // Allow for further calculations:
    printf("Another round? (y/n) ");
    char choice;
    scanf(" %c", &choice);
    if (choice == 'n') {
      printf("Mission accomplished! Shutting down...\n");
      break; // Evacuate the danger zone!
    }
  }

  return 0; // Return to tranquility... or is it?
}