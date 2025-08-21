//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: calm
#include <stdio.h>
#include <math.h>

int main() {
  char input[100];
  double num1, num2, result = 0;
  int choice;

  printf("Enter first number: ");
  scanf("%lf", &num1);

  printf("Select operation:\n");
  printf("1. Add\n");
  printf("2. Subtract\n");
  printf("3. Multiply\n");
  printf("4. Divide\n");
  printf("5. Power\n");
  printf("6. Square root\n");
  scanf("%d", &choice);

  switch (choice) {
    case 1:
      printf("Enter second number: ");
      scanf("%lf", &num2);
      result = num1 + num2;
      break;
    case 2:
      printf("Enter second number: ");
      scanf("%lf", &num2);
      result = num1 - num2;
      break;
    case 3:
      printf("Enter second number: ");
      scanf("%lf", &num2);
      result = num1 * num2;
      break;
    case 4:
      printf("Enter second number: ");
      scanf("%lf", &num2);
      if (num2 == 0) {
        printf("Error: Division by zero\n");
      } else {
        result = num1 / num2;
      }
      break;
    case 5:
      printf("Enter power: ");
      scanf("%lf", &num2);
      result = pow(num1, num2);
      break;
    case 6:
      result = sqrt(num1);
      break;
  }

  printf("Result: %lf\n", result);

  return 0;
}