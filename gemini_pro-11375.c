//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Romeo and Juliet style scientific calculator
int main()
{
  // Declare variables
  double num1, num2, result;
  char operator;

  // Introduction
  printf("Romeo: Welcome to the scientific calculator, fair Juliet.\n");
  printf("Juliet: My love, I am ready to explore the mysteries of mathematics with thee.\n");

  // Loop for calculations
  while (1)
  {
    // Input the numbers
    printf("Romeo: Enter the first number, my Juliet:\n");
    scanf("%lf", &num1);
    printf("Juliet: Now, enter the second number, Romeo:\n");
    scanf("%lf", &num2);

    // Input the operator
    printf("Romeo: What operation wouldst thou like to perform, Juliet? (+, -, *, /, %, ^):\n");
    scanf(" %c", &operator);

    // Calculate the result
    switch (operator)
    {
    case '+':
      result = num1 + num2;
      printf("Romeo: The sum of %lf and %lf is %lf.\n", num1, num2, result);
      break;
    case '-':
      result = num1 - num2;
      printf("Romeo: The difference between %lf and %lf is %lf.\n", num1, num2, result);
      break;
    case '*':
      result = num1 * num2;
      printf("Romeo: The product of %lf and %lf is %lf.\n", num1, num2, result);
      break;
    case '/':
      if (num2 == 0)
        printf("Romeo: Division by zero is undefined, Juliet.\n");
      else
      {
        result = num1 / num2;
        printf("Romeo: The quotient of %lf and %lf is %lf.\n", num1, num2, result);
      }
      break;
    case '%':
      result = fmod(num1, num2);
      printf("Romeo: The remainder of %lf divided by %lf is %lf.\n", num1, num2, result);
      break;
    case '^':
      result = pow(num1, num2);
      printf("Romeo: The power of %lf raised to %lf is %lf.\n", num1, num2, result);
      break;
    default:
      printf("Romeo: Invalid operator, Juliet.\n");
    }

    // Check if the user wants to continue
    char choice;
    printf("Juliet: Wouldst thou like to perform another calculation, Romeo? (y/n):\n");
    scanf(" %c", &choice);
    if (choice == 'n')
      break;
  }

  // Farewell
  printf("Romeo: Farewell, my Juliet. May the numbers guide thee on thy path.\n");
  printf("Juliet: Farewell, Romeo. May the calculator forever be a symbol of our love.\n");

  return 0;
}