//Gemma-7B DATASET v1.0 Category: Educational ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>

void main()
{
  int number_of_operations = 0;
  int operation_type = 0;
  float number_one = 0.0f;
  float number_two = 0.0f;

  printf("Please select an operation type:");
  printf("\n1. Addition");
  printf("\n2. Subtraction");
  printf("\n3. Multiplication");
  printf("\n4. Division");

  scanf("%d", &operation_type);

  switch (operation_type)
  {
    case 1:
      printf("Enter two numbers:");
      scanf("%f %f", &number_one, &number_two);
      float result = number_one + number_two;
      printf("The result is: %.2f", result);
      break;

    case 2:
      printf("Enter two numbers:");
      scanf("%f %f", &number_one, &number_two);
      result = number_one - number_two;
      printf("The result is: %.2f", result);
      break;

    case 3:
      printf("Enter two numbers:");
      scanf("%f %f", &number_one, &number_two);
      result = number_one * number_two;
      printf("The result is: %.2f", result);
      break;

    case 4:
      printf("Enter two numbers:");
      scanf("%f %f", &number_one, &number_two);
      result = number_one / number_two;
      printf("The result is: %.2f", result);
      break;

    default:
      printf("Invalid operation type.");
  }

  number_of_operations++;

  printf("\nNumber of operations: %d", number_of_operations);

  return 0;
}