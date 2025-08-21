//Gemma-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
  int num1, num2, num3;
  srand(time(NULL));
  num1 = rand() % 10;
  num2 = rand() % 10;
  num3 = rand() % 10;

  printf("Welcome to the Crystal Ball!\n");
  printf("Three numbers have been chosen: %d, %d, and %d.\n", num1, num2, num3);

  if (num1 == num2)
  {
    printf("The first two numbers are the same.\n");
  }
  else if (num2 == num3)
  {
    printf("The second and third numbers are the same.\n");
  }
  else if (num1 == num3)
  {
    printf("The first and third numbers are the same.\n");
  }
  else
  {
    printf("No numbers are the same.\n");
  }

  if (num1 > num2)
  {
    printf("The first number is greater than the second number.\n");
  }
  else if (num2 > num3)
  {
    printf("The second number is greater than the third number.\n");
  }
  else if (num3 > num1)
  {
    printf("The third number is greater than the first number.\n");
  }
  else
  {
    printf("No numbers are greater than each other.\n");
  }

  printf("Thank you for visiting the Crystal Ball.\n");

  return 0;
}