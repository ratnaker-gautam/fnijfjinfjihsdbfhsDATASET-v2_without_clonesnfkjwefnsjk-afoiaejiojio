//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BUFFER_SIZE 1024

int main() {
  char buffer[MAX_BUFFER_SIZE];
  double result = 0.0;
  int i = 0;
  char operator = '\0';

  printf("Enter an expression: ");

  // Get the expression from the user
  fgets(buffer, MAX_BUFFER_SIZE, stdin);

  // Loop over the expression and process each character
  for (i = 0; buffer[i] != '\0'; i++) {
    // Check if the character is an operator
    if (buffer[i] == '+' || buffer[i] == '-' || buffer[i] == '*' || buffer[i] == '/' || buffer[i] == '^') {
      operator = buffer[i];
    }
    // Check if the character is a number
    else if (buffer[i] >= '0' && buffer[i] <= '9') {
      // Convert the number to an integer
      int number = buffer[i] - '0';

      // Check if the operator is valid
      if (operator != '\0') {
        // Calculate the result of the operation
        switch (operator) {
          case '+':
            result += number;
            break;
          case '-':
            result -= number;
            break;
          case '*':
            result *= number;
            break;
          case '/':
            if (number == 0) {
              printf("Error: division by zero is not allowed\n");
              return 1;
            }
            result /= number;
            break;
          case '^':
            result = pow(result, number);
            break;
          default:
            printf("Error: invalid operator\n");
            return 1;
        }

        // Reset the operator
        operator = '\0';
      } else {
        // Store the number in the buffer
        buffer[i] = number + '0';
      }
    }
  }

  // Check if there is a remaining operator
  if (operator != '\0') {
    printf("Error: incomplete expression\n");
    return 1;
  }

  // Print the result
  printf("The result is: %.2lf\n", result);

  return 0;
}