//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
  char buffer[MAX_BUFFER_SIZE];
  int i = 0;
  double result = 0;
  double num1 = 0;
  double num2 = 0;
  char operator = '\0';

  printf("Enter an expression: ");

  // Get the user input
  while (1)
  {
    char ch = getchar();

    // Check if the user has entered an operator or a number
    if (ch >= 'a' && ch <= 'z')
    {
      operator = ch;
      break;
    }
    else if (ch >= '0' && ch <= '9')
    {
      buffer[i++] = ch;
    }
    else if (ch == '\n')
    {
      break;
    }
  }

  // Calculate the result
  switch (operator)
  {
    case '+':
      num1 = atof(buffer);
      num2 = atof(buffer + i);
      result = num1 + num2;
      break;
    case '-':
      num1 = atof(buffer);
      num2 = atof(buffer + i);
      result = num1 - num2;
      break;
    case '*':
      num1 = atof(buffer);
      num2 = atof(buffer + i);
      result = num1 * num2;
      break;
    case '/':
      num1 = atof(buffer);
      num2 = atof(buffer + i);
      result = num1 / num2;
      break;
  }

  // Print the result
  printf("The result is: %.2lf\n", result);

  return 0;
}