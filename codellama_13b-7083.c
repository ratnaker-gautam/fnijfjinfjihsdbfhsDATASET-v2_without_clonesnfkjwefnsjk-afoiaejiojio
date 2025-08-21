//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Linus Torvalds
#include <stdio.h>
  #include <stdlib.h>
  #include <math.h>

  int main() {
    int choice;
    float num1, num2, result;

    printf("Scientific Calculator\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Exponentiation\n");
    printf("6. Square root\n");
    printf("7. Exit\n");

    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
      case 1:
        printf("Enter two numbers: ");
        scanf("%f %f", &num1, &num2);
        result = num1 + num2;
        printf("The result is %f\n", result);
        break;
      case 2:
        printf("Enter two numbers: ");
        scanf("%f %f", &num1, &num2);
        result = num1 - num2;
        printf("The result is %f\n", result);
        break;
      case 3:
        printf("Enter two numbers: ");
        scanf("%f %f", &num1, &num2);
        result = num1 * num2;
        printf("The result is %f\n", result);
        break;
      case 4:
        printf("Enter two numbers: ");
        scanf("%f %f", &num1, &num2);
        result = num1 / num2;
        printf("The result is %f\n", result);
        break;
      case 5:
        printf("Enter two numbers: ");
        scanf("%f %f", &num1, &num2);
        result = pow(num1, num2);
        printf("The result is %f\n", result);
        break;
      case 6:
        printf("Enter a number: ");
        scanf("%f", &num1);
        result = sqrt(num1);
        printf("The result is %f\n", result);
        break;
      case 7:
        printf("Exiting...\n");
        return 0;
      default:
        printf("Invalid choice\n");
        break;
    }

    return 0;
  }